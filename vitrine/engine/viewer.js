// VITRINE WebGL 2 viewer.
// Same lighting model as the C++ renderer in spirit: shadow map, GGX, procedural
// studio environment, filmic tone map. The page owns layout, copy and vitrineing.
//
//   const view = vitrine(canvas);
//   view.draw({yaw: .3, pitch: .1, distance: 4.2, progress: 0});
//   view.setColors({body: '#3E7F6E'});   view.open();   view.reset();
window.vitrine = function (canvas, scene = window.VITRINE_SCENE, options = {}) {
  const gl = canvas.getContext('webgl2', {alpha: true, antialias: true, premultipliedAlpha: false});
  if (!gl || !scene || !scene.parts || !scene.parts.length)
    throw Error('VITRINE needs WebGL 2 and a scene built by build.py');

  const KEY = norm([-0.62, 0.95, 0.55]);
  const FILL = norm([0.55, 0.30, 0.85]);
  const RIM = norm([0.88, 0.34, -0.42]);

  function norm(v) { const n = Math.hypot(v[0], v[1], v[2]) || 1; return [v[0] / n, v[1] / n, v[2] / n]; }

  // ---------------------------------------------------------------- studio environment
  // Built the same way the C++ renderer builds it: a lat-long radiance map, blurred
  // copies for rougher reflections, and a cosine-convolved irradiance table. The two
  // renderers then agree because they are fed the same numbers, not similar ones.
  const ENV_W = 256, ENV_H = 128, ENV_LEVELS = 5, ENV_SCALE = 3.0, IRR_SCALE = 9;
  const ENV_W2 = 64, ENV_H2 = 32;

  function envRadiance(d) {
    const zen = [0.20, 0.24, 0.33], hor = [0.46, 0.48, 0.52], gnd = [0.10, 0.095, 0.09];
    const mix = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];
    let c;
    if (d[1] >= 0) c = mix(hor, zen, Math.pow(Math.min(1, Math.max(0, d[1])), 0.6));
    else c = mix([hor[0] * 0.9, hor[1] * 0.9, hor[2] * 0.9], gnd, Math.pow(Math.min(1, -d[1]), 0.45));
    const kd = Math.max(0, d[0] * KEY[0] + d[1] * KEY[1] + d[2] * KEY[2]);
    const k = 8.0 * Math.pow(kd, 90.0);
    const fd = Math.max(0, d[0] * FILL[0] + d[1] * FILL[1] + d[2] * FILL[2]);
    const f = 1.3 * Math.pow(fd, 3.0);
    const rd = Math.max(0, d[0] * RIM[0] + d[1] * RIM[1] + d[2] * RIM[2]);
    const r = 6.0 * Math.pow(rd, 200.0);
    return [c[0] + 1.00 * k + 0.52 * f + 1.00 * r,
            c[1] + 0.97 * k + 0.60 * f + 0.93 * r,
            c[2] + 0.92 * k + 0.74 * f + 0.80 * r];
  }

  function dirFromLatLong(u, v) {
    const theta = u * Math.PI * 2, phi = v * Math.PI, sp = Math.sin(phi);
    return [sp * Math.cos(theta), Math.cos(phi), -sp * Math.sin(theta)];
  }

  function buildEnvLevels() {
    const levels = [];
    const base = new Float32Array(ENV_W * ENV_H * 3);
    for (let y = 0; y < ENV_H; y++) for (let x = 0; x < ENV_W; x++) {
      const c = envRadiance(dirFromLatLong((x + 0.5) / ENV_W, (y + 0.5) / ENV_H));
      const o = (y * ENV_W + x) * 3;
      base[o] = c[0]; base[o + 1] = c[1]; base[o + 2] = c[2];
    }
    levels.push({ w: ENV_W, h: ENV_H, data: base });
    for (let l = 1; l < ENV_LEVELS; l++) {
      const pw = levels[l - 1].w, ph = levels[l - 1].h, src = levels[l - 1].data;
      const w = Math.max(8, pw >> 1), h = Math.max(4, ph >> 1);
      const tmp = new Float32Array(w * h * 3);
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
        for (let c = 0; c < 3; c++) {
          let acc = 0;
          for (let j = 0; j < 2; j++) for (let i = 0; i < 2; i++) {
            const sx = Math.min(pw - 1, x * 2 + i), sy = Math.min(ph - 1, y * 2 + j);
            acc += src[(sy * pw + sx) * 3 + c];
          }
          tmp[(y * w + x) * 3 + c] = acc / 4;
        }
      }
      const k = [1 / 16, 4 / 16, 6 / 16, 4 / 16, 1 / 16];
      const pass = new Float32Array(w * h * 3);
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let c = 0; c < 3; c++) {
        let acc = 0;
        for (let i = -2; i <= 2; i++) acc += tmp[(y * w + ((x + i + w) % w)) * 3 + c] * k[i + 2];
        pass[(y * w + x) * 3 + c] = acc;
      }
      const out = new Float32Array(w * h * 3);
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let c = 0; c < 3; c++) {
        let acc = 0;
        for (let j = -2; j <= 2; j++) {
          const sy = Math.min(h - 1, Math.max(0, y + j));
          acc += pass[(sy * w + x) * 3 + c] * k[j + 2];
        }
        out[(y * w + x) * 3 + c] = acc;
      }
      levels.push({ w, h, data: out });
    }
    return levels;
  }

  function buildIrradiance(base) {
    const SW = 32, SH = 16;
    const src = [];
    for (let y = 0; y < SH; y++) for (let x = 0; x < SW; x++)
      src.push(envRadiance(dirFromLatLong((x + 0.5) / SW, (y + 0.5) / SH)));
    const out = new Float32Array(ENV_W2 * ENV_H2 * 3);
    for (let y = 0; y < ENV_H2; y++) for (let x = 0; x < ENV_W2; x++) {
      const n = dirFromLatLong((x + 0.5) / ENV_W2, (y + 0.5) / ENV_H2);
      const acc = [0, 0, 0];
      let wsum = 0;
      for (let sy = 0; sy < SH; sy++) {
        const phi = (sy + 0.5) / SH * Math.PI;
        const dw = Math.sin(phi) * (Math.PI / SH) * (Math.PI * 2 / SW);
        for (let sx = 0; sx < SW; sx++) {
          const d = dirFromLatLong((sx + 0.5) / SW, (sy + 0.5) / SH);
          const c = d[0] * n[0] + d[1] * n[1] + d[2] * n[2];
          if (c <= 0) continue;
          const s3 = src[sy * SW + sx];
          acc[0] += s3[0] * c * dw; acc[1] += s3[1] * c * dw; acc[2] += s3[2] * c * dw;
          wsum += c * dw;
        }
      }
      const o = (y * ENV_W2 + x) * 3;
      if (wsum > 0) {
        out[o] = acc[0] / wsum * Math.PI; out[o + 1] = acc[1] / wsum * Math.PI; out[o + 2] = acc[2] / wsum * Math.PI;
      }
    }
    return out;
  }

  function uploadTexture(levels, scale) {
    const tex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, tex);
    for (let l = 0; l < levels.length; l++) {
      const { w, h, data } = levels[l];
      const bytes = new Uint8Array(w * h * 4);
      for (let i = 0, j = 0; i < w * h * 3; i += 3, j += 4) {
        bytes[j] = Math.min(255, Math.round(data[i] * scale));
        bytes[j + 1] = Math.min(255, Math.round(data[i + 1] * scale));
        bytes[j + 2] = Math.min(255, Math.round(data[i + 2] * scale));
        bytes[j + 3] = 255;
      }
      gl.texImage2D(gl.TEXTURE_2D, l, gl.RGBA, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, bytes);
    }
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAX_LEVEL, levels.length - 1);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.REPEAT);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    return tex;
  }

  function uploadTable(data, w, h, scale) {
    const tex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, tex);
    const bytes = new Uint8Array(w * h * 4);
    for (let i = 0, j = 0; i < w * h * 3; i += 3, j += 4) {
      bytes[j] = Math.min(255, Math.round(data[i] * scale));
      bytes[j + 1] = Math.min(255, Math.round(data[i + 1] * scale));
      bytes[j + 2] = Math.min(255, Math.round(data[i + 2] * scale));
      bytes[j + 3] = 255;
    }
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, bytes);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.REPEAT);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    return tex;
  }

  const envLevels = buildEnvLevels();
  const envTexture = uploadTexture(envLevels, ENV_SCALE);
  const irrTexture = uploadTable(buildIrradiance(envLevels[0].data), ENV_W2, ENV_H2, IRR_SCALE);

  // ---------------------------------------------------------------- shadow pass
  const SM = 1024;
  const shadowTex = gl.createTexture();
  gl.bindTexture(gl.TEXTURE_2D, shadowTex);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.DEPTH_COMPONENT24, SM, SM, 0, gl.DEPTH_COMPONENT, gl.UNSIGNED_INT, null);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  const shadowFbo = gl.createFramebuffer();
  gl.bindFramebuffer(gl.FRAMEBUFFER, shadowFbo);
  gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.TEXTURE_2D, shadowTex, 0);
  gl.bindFramebuffer(gl.FRAMEBUFFER, null);

  const depthProgram = gl.createProgram();
  function attach(program, type, body) {
    const s = gl.createShader(type);
    gl.shaderSource(s, '#version 300 es\nprecision highp float;\n' + body);
    gl.compileShader(s);
    if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(s));
    gl.attachShader(program, s); gl.deleteShader(s);
  }
  attach(depthProgram, gl.VERTEX_SHADER, [
    'layout(location=0) in vec3 position;',
    'uniform vec3 pivot,travel,axis,lx,ly,lz; uniform float angle,t,lscale,lnear,lfar;',
    'vec3 rot(vec3 v,vec3 a,float r){return v*cos(r)+cross(a,v)*sin(r)+a*dot(a,v)*(1.-cos(r));}',
    'void main(){ vec3 p=rot(position-pivot,axis,angle*t)+pivot+travel*t;',
    '  gl_Position=vec4(dot(p,lx)/lscale,dot(p,ly)/lscale,2.*((dot(p,lz)-lnear)/(lfar-lnear))-1.,1.); }'
  ].join('\n'));
  attach(depthProgram, gl.FRAGMENT_SHADER, 'void main(){}');
  gl.linkProgram(depthProgram);
  if (!gl.getProgramParameter(depthProgram, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(depthProgram));

  // ---------------------------------------------------------------- main program
  const program = gl.createProgram();
  attach(program, gl.VERTEX_SHADER, [
    'layout(location=0) in vec3 position; layout(location=1) in vec3 normal;',
    'uniform vec3 pivot,travel,axis,lx,ly,lz; uniform float angle,t,yaw,pitch,distanceZ,aspect;',
    'uniform float lscale,lnear,lfar;',
    'out vec3 N; out vec3 W; out vec4 L;',
    'vec3 rot(vec3 v,vec3 a,float r){return v*cos(r)+cross(a,v)*sin(r)+a*dot(a,v)*(1.-cos(r));}',
    'vec3 orbit(vec3 v){return rot(rot(v,vec3(0,1,0),yaw),vec3(1,0,0),pitch);}',
    'void main(){',
    ' vec3 p=orbit(rot(position-pivot,axis,angle*t)+pivot+travel*t);',
    ' N=orbit(rot(normal,axis,angle*t)); W=p;',
    ' L=vec4(dot(p,lx)/lscale,dot(p,ly)/lscale,2.*((dot(p,lz)-lnear)/(lfar-lnear))-1.,1.);',
    ' gl_Position=vec4(2.6*p.x/aspect,2.6*p.y,1.002*(distanceZ-p.z)-.2002,distanceZ-p.z);',
    '}'
  ].join('\n'));
  attach(program, gl.FRAGMENT_SHADER, [
    'in vec3 N; in vec3 W; in vec4 L; out vec4 frag;',
    'uniform vec3 base, keyDir, fillDir, rimDir, eye;',
    'uniform float rough, metal, exposure;',
    'uniform sampler2D shadowMap; uniform float shadowTexel;',
    'uniform sampler2D envMap; uniform sampler2D irrMap;',
    'const float PI = 3.14159265;',
    'const float ENV_SCALE = 3.0;',
    'const float IRR_SCALE = 9.0;',
    'const float ENV_LEVELS = 5.0;',
    'vec2 latlong(vec3 d){ float u = atan(-d.z, d.x) / 6.2831853; if(u < 0.) u += 1.;',
    '  return vec2(u, acos(clamp(d.y,-1.,1.)) / 3.14159265); }',
    'vec3 env(vec3 d){ return textureLod(envMap, latlong(d), 0.).rgb * ENV_SCALE; }',
    'float shadow(vec3 p, vec3 n, float NoL){',
    '  vec3 c = L.xyz / L.w * .5 + .5;',
    '  if(c.x<0.||c.x>1.||c.y<0.||c.y>1.) return 1.;',
    '  float bias = .0012 + .004*(1.-NoL);',
    '  float lit = 0.;',
    '  for(int j=-1;j<=1;j++) for(int i=-1;i<=1;i++){',
    '    float d = texture(shadowMap, c.xy + vec2(float(i),float(j))*shadowTexel).r;',
    '    lit += (c.z - bias) <= d ? 1. : 0.;',
    '  }',
    '  return lit/9.;',
    '}',
    'float D_GGX(float NoH, float a){ float a2=a*a, d=NoH*NoH*(a2-1.)+1.; return a2/(PI*d*d+1e-6); }',
    'float G_Smith(float NoV, float NoL, float a){ float k=a*.5; return (NoV/(NoV*(1.-k)+k))*(NoL/(NoL*(1.-k)+k)); }',
    'vec3 fresnel(vec3 f0, float u){ return f0 + (1.-f0)*pow(1.-clamp(u,0.,1.),5.); }',
    'void main(){',
    '  vec3 n = normalize(gl_FrontFacing ? N : -N);',
    '  vec3 v = normalize(eye - W);',
    '  if(dot(n,v) < 0.) n = -n;',
    '  float NoV = max(1e-4, dot(n,v));',
    '  float a = max(.045, rough*rough);',
    '  vec3 albedo = pow(base, vec3(2.2));',
    '  vec3 f0 = mix(vec3(.045), albedo, metal);',
    '  vec3 color = vec3(0.);',
    '  float NoL = max(dot(n,keyDir),0.);',
    '  if(NoL > 0.){',
    '    float vis = shadow(W,n,NoL);',
    '    vec3 h = normalize(v+keyDir);',
    '    float NoH = max(dot(n,h),0.), VoH = max(dot(v,h),0.);',
    '    vec3 F = fresnel(f0,VoH);',
    '    float spec = D_GGX(NoH,a)*G_Smith(NoV,NoL,a)/(4.*NoV*NoL+1e-6);',
    '    color += (F*spec + (1.-F)*(1.-metal)*albedo/PI) * (NoL*vis*4.2);',
    '  }',
    '  color += albedo*(1.-metal)*(max(dot(n,fillDir),0.)*1.15/PI);',
    '  vec3 r = reflect(-v,n);',
    '  vec3 irr = texture(irrMap, latlong(n)).rgb * IRR_SCALE;',
    '  vec3 pre = textureLod(envMap, latlong(r), clamp(rough,0.,1.) * (ENV_LEVELS - 1.)).rgb * ENV_SCALE;',
    '  float scale = 1. - rough*.5, bias = rough*.045;',
    '  color += albedo*(1.-metal)*irr/PI + pre*(f0*scale + vec3(bias));',
    '  color *= exposure;',
    '  color = clamp((color*(2.51*color+.03))/(color*(2.43*color+.59)+.14),0.,1.);',
    '  frag = vec4(pow(color, vec3(1./2.2)), 1.);',
    '}'
  ].join('\n'));
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));

  const u = {};
  for (const k of ['pivot', 'travel', 'axis', 'angle', 't', 'yaw', 'pitch', 'distanceZ', 'aspect',
                   'base', 'rough', 'metal', 'exposure', 'lx', 'ly', 'lz', 'lscale', 'lnear', 'lfar',
                   'shadowMap', 'shadowTexel', 'eye', 'envMap', 'irrMap'])
    u[k] = gl.getUniformLocation(program, k);
  const du = {};
  for (const k of ['pivot', 'travel', 'axis', 'angle', 't', 'lx', 'ly', 'lz', 'lscale', 'lnear', 'lfar'])
    du[k] = gl.getUniformLocation(depthProgram, k);

  // ---------------------------------------------------------------- light basis
  // Light space is built directly from the key direction: no matrix inversion, no
  // sign traps, and the depth pass and the lit pass share the exact same mapping.
  const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
  const KEY_AXIS_X = norm(cross([0, 1, 0], KEY));
  const KEY_AXIS_Y = norm(cross(KEY, KEY_AXIS_X));

  const parts = scene.parts.map(p => {
    const vao = gl.createVertexArray();
    gl.bindVertexArray(vao);
    const vb = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, vb);
    gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(p.vertices), gl.STATIC_DRAW);
    const ib = gl.createBuffer(); gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, ib);
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, new Uint32Array(p.indices), gl.STATIC_DRAW);
    for (let i = 0; i < 2; i++) {
      gl.enableVertexAttribArray(i);
      gl.vertexAttribPointer(i, 3, gl.FLOAT, false, 24, i * 12);
    }
    return {p, vao, vb, ib};
  });
  let extent = 0.01;
  for (const {p} of parts) for (let i = 0; i < p.vertices.length; i += 6)
    extent = Math.max(extent, Math.hypot(p.vertices[i], p.vertices[i + 1], p.vertices[i + 2]));
  const lightScale = extent * 1.9, lightNear = -extent * 2.5, lightFar = extent * 2.5;
  function bindLight(program, loc) {
    gl.uniform3fv(loc.lx, KEY_AXIS_X);
    gl.uniform3fv(loc.ly, KEY_AXIS_Y);
    gl.uniform3fv(loc.lz, KEY);
    gl.uniform1f(loc.lscale, lightScale);
    gl.uniform1f(loc.lnear, lightNear);
    gl.uniform1f(loc.lfar, lightFar);
  }

  // ---------------------------------------------------------------- state
  const state = {
    yaw: options.yaw !== undefined ? options.yaw : 0.35,
    pitch: options.pitch !== undefined ? options.pitch : 0.1,
    distance: options.distance !== undefined ? options.distance : 4.3,
    progress: 0,
    parts: {},
    exposure: options.exposure !== undefined ? options.exposure : 1.05,
    colors: {}, materials: {}, open: 0
  };
  let frames = 0, disposed = false, raf = null, anim = null, inertia = null;

  function colorToRgb(c) {
    if (typeof c === 'number') return [((c >> 16) & 255) / 255, ((c >> 8) & 255) / 255, (c & 255) / 255];
    const h = String(c).replace('#', '');
    return [parseInt(h.slice(0, 2), 16) / 255, parseInt(h.slice(2, 4), 16) / 255, parseInt(h.slice(4, 6), 16) / 255];
  }

  function drawShadow(progress) {
    gl.bindFramebuffer(gl.FRAMEBUFFER, shadowFbo);
    gl.viewport(0, 0, SM, SM);
    gl.clear(gl.DEPTH_BUFFER_BIT);
    gl.enable(gl.DEPTH_TEST);
    gl.useProgram(depthProgram);
    bindLight(depthProgram, du);
    for (const {p, vao} of parts) {
      gl.bindVertexArray(vao);
      for (const k of ['axis', 'pivot', 'travel']) gl.uniform3fv(du[k], p[k]);
      gl.uniform1f(du.angle, p.angle);
      gl.uniform1f(du.t, state.parts[p.id] !== undefined ? state.parts[p.id] : progress);
      gl.drawElements(gl.TRIANGLES, p.indices.length, gl.UNSIGNED_INT, 0);
    }
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
  }

  function draw(overrides) {
    if (disposed) return;
    const s = Object.assign({}, state, overrides || {});
    const dpr = Math.min(2, window.devicePixelRatio || 1);
    const w = Math.max(1, Math.round(canvas.clientWidth * dpr));
    const h = Math.max(1, Math.round(canvas.clientHeight * dpr));
    if (canvas.width !== w || canvas.height !== h) { canvas.width = w; canvas.height = h; }

    drawShadow(s.progress);

    gl.viewport(0, 0, w, h);
    gl.clearColor(0, 0, 0, 0);
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    gl.useProgram(program);
    gl.enable(gl.DEPTH_TEST);
    gl.activeTexture(gl.TEXTURE0);
    gl.bindTexture(gl.TEXTURE_2D, shadowTex);
    gl.uniform1i(u.shadowMap, 0);
    gl.uniform1f(u.shadowTexel, 1 / SM);
    gl.activeTexture(gl.TEXTURE1);
    gl.bindTexture(gl.TEXTURE_2D, envTexture);
    gl.uniform1i(u.envMap, 1);
    gl.activeTexture(gl.TEXTURE2);
    gl.bindTexture(gl.TEXTURE_2D, irrTexture);
    gl.uniform1i(u.irrMap, 2);
    gl.activeTexture(gl.TEXTURE0);
    bindLight(program, u);
    gl.uniform1f(u.aspect, w / h);
    gl.uniform1f(u.distanceZ, s.distance);
    gl.uniform1f(u.yaw, s.yaw);
    gl.uniform1f(u.pitch, s.pitch);
    gl.uniform1f(u.exposure, s.exposure);
    gl.uniform3fv(u.keyDir, KEY);
    gl.uniform3fv(u.fillDir, FILL);
    gl.uniform3fv(u.rimDir, RIM);
    gl.uniform3fv(u.eye, [0, 0, s.distance]);
    for (const {p, vao} of parts) {
      gl.bindVertexArray(vao);
      for (const k of ['axis', 'pivot', 'travel']) gl.uniform3fv(u[k], p[k]);
      gl.uniform1f(u.angle, p.angle);
      const m = state.materials[p.id] || {};
      const c = state.colors[p.id] !== undefined ? state.colors[p.id] : p.color;
      gl.uniform3fv(u.base, colorToRgb(c));
      gl.uniform1f(u.rough, m.rough !== undefined ? m.rough : p.rough);
      gl.uniform1f(u.metal, m.metal !== undefined ? m.metal : p.metal);
      gl.uniform1f(u.t, state.parts[p.id] !== undefined ? state.parts[p.id] : s.progress);
      gl.drawElements(gl.TRIANGLES, p.indices.length, gl.UNSIGNED_INT, 0);
    }
    frames++;
    canvas.dataset.vitrineBuild = scene.build;
    canvas.dataset.vitrineFrames = String(frames);
  }

  // ---------------------------------------------------------------- animation
  const reduce = window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  function ease(t) { return t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2; }
  function tick() {
    let busy = false;
    const now = performance.now();
    if (anim) {
      const k = Math.min(1, (now - anim.start) / anim.duration);
      state[anim.key] = anim.from + (anim.to - anim.from) * ease(k);
      if (k >= 1) anim = null; else busy = true;
    }
    if (inertia) {
      state.yaw += inertia.vy; state.pitch = clamp(state.pitch + inertia.vx, -1.2, 1.2);
      inertia.vy *= 0.93; inertia.vx *= 0.93;
      if (Math.abs(inertia.vy) < 0.0004 && Math.abs(inertia.vx) < 0.0004) inertia = null; else busy = true;
    }
    draw();
    if (busy) raf = requestAnimationFrame(tick); else raf = null;
  }
  function kick() { if (!raf) raf = requestAnimationFrame(tick); }
  function clamp(x, a, b) { return x < a ? a : (x > b ? b : x); }
  function animate(key, to, duration) {
    if (reduce) { state[key] = to; draw(); return; }
    anim = {key, from: state[key], to, start: performance.now(), duration: duration || 720};
    kick();
  }

  // ---------------------------------------------------------------- controls
  const pointers = new Map();
  let last = null, pinchStart = 0, distanceStart = 0;
  if (options.controls !== false) {
    canvas.style.touchAction = 'none';
    canvas.addEventListener('pointerdown', e => {
      canvas.setPointerCapture(e.pointerId);
      pointers.set(e.pointerId, {x: e.clientX, y: e.clientY});
      last = {x: e.clientX, y: e.clientY};
      inertia = null;
      if (pointers.size === 2) {
        const [a, b] = [...pointers.values()];
        pinchStart = Math.hypot(a.x - b.x, a.y - b.y);
        distanceStart = state.distance;
      }
    });
    canvas.addEventListener('pointermove', e => {
      if (!pointers.has(e.pointerId)) return;
      pointers.set(e.pointerId, {x: e.clientX, y: e.clientY});
      if (pointers.size === 2) {
        const [a, b] = [...pointers.values()];
        const d = Math.hypot(a.x - b.x, a.y - b.y);
        if (pinchStart > 0) state.distance = clamp(distanceStart * (pinchStart / d), 2.4, 9);
        draw();
        return;
      }
      if (!last) return;
      const dx = e.clientX - last.x, dy = e.clientY - last.y;
      state.yaw += dx / 150;
      state.pitch = clamp(state.pitch + dy / 260, -1.2, 1.2);
      inertia = {vy: dx / 150 * 0.35, vx: dy / 260 * 0.35};
      last = {x: e.clientX, y: e.clientY};
      draw();
    });
    const up = e => {
      pointers.delete(e.pointerId);
      if (pointers.size === 0) { last = null; pinchStart = 0; if (inertia) kick(); }
    };
    canvas.addEventListener('pointerup', up);
    canvas.addEventListener('pointercancel', up);
    canvas.addEventListener('wheel', e => {
      e.preventDefault();
      state.distance = clamp(state.distance + Math.sign(e.deltaY) * 0.22, 2.4, 9);
      draw();
    }, {passive: false});
    canvas.addEventListener('keydown', e => {
      const step = 0.12;
      if (e.key === 'ArrowLeft') { state.yaw -= step; draw(); }
      else if (e.key === 'ArrowRight') { state.yaw += step; draw(); }
      else if (e.key === 'ArrowUp') { state.pitch = clamp(state.pitch - step, -1.2, 1.2); draw(); }
      else if (e.key === 'ArrowDown') { state.pitch = clamp(state.pitch + step, -1.2, 1.2); draw(); }
      else if (e.key === '+' || e.key === '=') { state.distance = clamp(state.distance - 0.3, 2.4, 9); draw(); }
      else if (e.key === '-') { state.distance = clamp(state.distance + 0.3, 2.4, 9); draw(); }
      else if (e.key === ' ') { e.preventDefault(); toggle(); }
      else if (e.key.toLowerCase() === 'r') { reset(); }
      else return;
      e.preventDefault();
    });
  }

  const api = {
    draw,
    get state() { return state; },
    setColors(map) { Object.assign(state.colors, map); draw(); },
    setMaterials(map) { Object.assign(state.materials, map); draw(); },
    setProgress(v) { state.progress = clamp(v, 0, 1); draw(); },
    setPartProgress(map) { Object.assign(state.parts, map); draw(); },
    toggle() { animate('progress', state.progress > 0.5 ? 0 : 1); },
    open() { animate('progress', 1); },
    close() { animate('progress', 0); },
    reset() {
      state.yaw = options.yaw !== undefined ? options.yaw : 0.35;
      state.pitch = options.pitch !== undefined ? options.pitch : 0.1;
      state.distance = options.distance !== undefined ? options.distance : 4.3;
      state.progress = 0;
      draw();
    },
    bench(n = 20) {
      const px = new Uint8Array(4);
      const sync = () => gl.readPixels(0, 0, 1, 1, gl.RGBA, gl.UNSIGNED_BYTE, px);  // forces the GPU to finish
      draw(); sync();
      const t0 = performance.now();
      for (let i = 0; i < n; i++) { draw({yaw: i * 0.11, pitch: 0.1, distance: 4.3}); sync(); }
      return (performance.now() - t0) / n;
    },
    dispose() {
      disposed = true;
      if (raf) cancelAnimationFrame(raf);
      for (const m of parts) { gl.deleteBuffer(m.vb); gl.deleteBuffer(m.ib); gl.deleteVertexArray(m.vao); }
      gl.deleteProgram(program); gl.deleteProgram(depthProgram);
      gl.deleteFramebuffer(shadowFbo); gl.deleteTexture(shadowTex);
    }
  };
  canvas.vitrine = api;
  api.draw();  // the live scene is on screen from the first frame
  return api;
};

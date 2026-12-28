<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — geometría renderizada por código" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md"><b>Español</b></a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: una tienda 3D construida solo con código

**VITRINE convierte un encargo escrito en una tienda 3D que funciona, y cada píxel sale de un renderizador en C++. Ningún generador de imágenes toca el proceso.**

Tú describes un producto. El agente escribe `product.cpp`, que describe el objeto como superficies matemáticas: la forma de cada pieza, su material y el eje sobre el que gira. Un paso de compilación compila ese código, renderiza las imágenes del catálogo en tu propia máquina y escribe un archivo de escena que el navegador dibuja en vivo con WebGL 2. Arrastra para girar, pellizca para acercar, cambia el acabado, abre la tapa.

No se descarga nada, nada lo genera un modelo y las imágenes no salen de tu ordenador.

- El paquete de la habilidad, listo para adjuntar a un agente: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- Los mismos archivos, legibles: [`vitrine/`](vitrine/).
- Seis ejemplos en [`examples/`](examples/): una heladería, un portafolio y una constructora como sitios completos, además de una silla que se arma sola, una vela que se consume y un anillo cortado de dos maneras.

> **Nota honesta sobre la demo.** Los precios, la cesta y el pago del ejemplo son ilustrativos; no se cobra ni se envía nada. Todas las imágenes de producto, incluido el banner de arriba, las renderiza `vitrine/engine/render.cpp` durante `python build.py`.

## 📑 Contenido

1. [Verlo antes de leerlo](#see)
2. [Qué es VITRINE](#what)
3. [Cómo una escena se vuelve imagen](#stack)
4. [Qué hace el motor](#engine)
5. [Empezar en cinco pasos](#start)
6. [Qué hay en el paquete](#package)
7. [Conectar tu producto](#wire)
8. [Comprobar antes de publicar](#check)
9. [Antes de empezar](#notes)
10. [Funciona en cualquier idioma](#languages)
11. [Contenido del repositorio](#files)
12. [Créditos y derechos](#rights)

<a name="see"></a>
## 🖼️ 1. Míralo antes de leerlo

Tres sitios completos vienen en este repositorio: una tienda, un portafolio y una página de empresa. Cada uno se construyó en Linux con `g++`, se auditó y se recorrió de principio a fin en 1440 px y 390 px. Las imágenes de abajo son esas ejecuciones, no maquetas.

### Tres sitios completos, construidos con la skill

Cada uno pasó por el camino entero: tipo de sitio, concepto escrito, dirección de arte, construcción, `build` / `audit` / `verify` y una crítica con nota. Nada de lo que sigue se dibujó a mano ni lo generó un modelo: cada imagen es un render de geometría C++ en el `product.cpp` de ese ejemplo.

| Tipo | La idea | Qué se mueve | Archivos |
| --- | --- | --- | --- |
| **Tienda**<br><sub>Gelato</sub> | Un vaso que se construye delante de ti. El sabor que eliges cambia el color **y la forma** de la bola; el número de bolas añade una tercera real, con su propia inclinación. | Botones de sabor, control de bolas, añadir a la bolsa | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="Tienda de helados"> |
| **Portafolio**<br><sub>Index</sub> | Cuatro placas y una esfera: cerradas son una escultura, abiertas cada placa es un proyecto del índice. Silencioso y editorial, sin precios ni carrito. | Arrastra para girar, espacio abre el índice, las filas mueven la separación | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="Página de portafolio"> |
| **Empresa**<br><sub>Sections</sub> | Un esqueleto de hormigón que llega como llega en obra: seis forjados apilados sobre la solera, cuatro pilares en pie, el núcleo pintado en su sitio. Pulsa construir y cada forjado sube en orden. | Construir el esqueleto, arrastrar para girar, contador de plantas | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="Página de la constructora"> |

Cada carpeta de ejemplo contiene `product.cpp` (la geometría), `views.json` (las cámaras), `journey.json` (el recorrido que hace el verificador) y `design.md` (el concepto escrito, las alternativas descartadas, la puerta de unicidad y la nota). Copia los cuatro archivos en una copia de este paquete y ejecuta `python3 build.py && python3 audit.py && python3 verify.py` para reproducir las cifras.

| Ejemplo | Triángulos | Construcción | Fotograma más lento (1440) | Nota |
| --- | --- | --- | --- | --- |
| Gelato | 52.752 | 2,30 s | 89,7 ms | 78 / 100 |
| Portfolio | 41.616 | 3,41 s | 78,0 ms | 79 / 100 |
| Sections | 79.904 | 2,72 s | 193,0 ms | 82 / 100 |

<sub>GL por software, en una máquina. Una GPU real es mucho más rápida; estas son cifras medidas, no estimaciones.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="Tienda de ejemplo a 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="Tienda de ejemplo a 390 px" width="42%">
</p>

<p align="center"><sub>Los ejemplos anteriores se quedan como están: <b>Cartesian</b>, una silla de dieciséis piezas, <b>Ember No. 3</b>, una vela cuya cera se consume en una sola traslación, y <b>Lattice</b>, un anillo cortado de dos maneras desde la misma fuente. Cada pieza lleva su propio recorrido y su eje, así que un solo valor de progreso lleva el montón a sus uniones.</sub></p>

<a name="what"></a>
## 🧠 2. Qué es VITRINE

Una habilidad es un conjunto de instrucciones que el agente lee antes de empezar. La primera de VITRINE es dura: **la imagen del producto no se genera, se renderiza.** Cada superficie, cada brillo y cada sombra se calculan a partir de geometría que puedes leer como código.

Eso cambia lo que hace el agente con un encargo vago. No puede coger una foto de una lámpara: tiene que decidir que la pantalla es un cono, el pie un cilindro y la base una copa, y que la pantalla sube por el eje Y cuando el visitante la abre. Esas decisiones son el diseño.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="Cinco etapas: encargo, código del producto, compilación, renders, tienda" width="100%">
  </picture>
</p>

| Etapa | Qué existe después |
| --- | --- |
| Encargo | Una decisión de producto: forma, acabado y el único detalle que merece revelarse |
| `product.cpp` | Superficies paramétricas con material, movimiento y punto de giro |
| `python build.py` | Malla compilada, validada, con hash y renderizada a PNG |
| `generated/` | `scene.js` para el navegador y un PNG por vista |
| Tienda | Escena en vivo, cambio de acabado, cesta, teclado y gestos |

<a name="stack"></a>
## ⚙️ 3. Cómo una escena se vuelve imagen

El renderizador es un único archivo C++17 sin dependencias. Recibe la malla por la entrada estándar y devuelve muestras RGBA por la salida; Python solo envuelve esos bytes en un PNG, sin pérdida.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="Etapas de render: malla, mapa de sombras, luz de estudio, curva tonal, composición" width="100%">
  </picture>
</p>

| Paso | Qué hace |
| --- | --- |
| Malla | Evalúa cada parche y calcula normales a partir de las derivadas |
| Sombras | Mapa de profundidad 2048² desde la luz principal, PCF 4×4, sesgo por normal |
| Luz | Especular GGX, irradiancia ponderada por coseno, sonda de entorno prefiltrda |
| Tono | Curva fílmica y transferencia sRGB, con tramado ordenado contra el banding |
| Composición | Cobertura sobremuestreada y alfa directo para la página |

> **Por qué importa.** Una imagen generada puede parecer convincente y estar mal: el producto quizá no exista como geometría, la luz puede venir de la nada y no hay forma de rehacerla desde otro ángulo. Aquí el ángulo, el acabado y la animación son entradas. Cambias una línea y el catálogo se reconstruye.

<a name="engine"></a>
## 🎛️ 4. Qué hace el motor

**Render.** Mapa de sombras con bordes suaves, entorno de estudio procedural para metal y vidrio, BRDF que conserva energía, mapeo tonal fílmico, bordes sobremuestreados y una semilla fija: la misma fuente produce siempre los mismos bytes.

**Visor.** Un dedo gira con inercia, dos dedos hacen zoom, la rueda acerca, las flechas giran, el espacio abre y cierra, `R` reinicia. Los botones de acabado llaman a `setColors` y cada cambio repinta desde el mismo archivo de escena del que salieron los renders.

**Compilación.** Compila el producto y el renderizador en paralelo, valida cada parche (ids únicos, normales unitarias, vértices finitos, índices válidos), renderiza las vistas en paralelo y escribe un manifiesto con tamaños y SHA-256.

**Comprobación.** `audit.py` falla ante un archivo ausente, obsoleto, en blanco, mal formado, no registrado o por encima del presupuesto. `verify.py` conduce un navegador real: primera pantalla, llamadas de dibujo iguales a la escena C++, un arrastre que debe girar, cambio de acabado, animación de la tapa, movimiento reducido y el respaldo sin WebGL.

<a name="start"></a>
## 🚀 5. Empezar en cinco pasos

1. Descarga [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip) de este repositorio.
2. Abre un proyecto vacío en tu agente de código ([Codex](https://openai.com/codex/), Claude Code, OpenCode; cualquiera que lea archivos y ejecute comandos).
3. Adjunta el zip y describe el producto en una o dos líneas: *«una vasija de latón con tapa»*.
4. Deja que compile y abre la vista local para probar el objeto.
5. Pide un cambio —un acabado, un ángulo, una revelación más lenta— y mira cómo se reconstruye el catálogo.

Lo mismo a mano, desde el repositorio:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

Luego abre `http://localhost:8000`. En Windows, copia el contenido de `vitrine/` y `examples/cartesian/` a una carpeta nueva y ejecuta los dos últimos comandos.

**Qué necesitas:** Python 3 y un compilador C++17 (`g++`, `clang++` o MSVC; elige con `CXX`). Sin librerías, sin descargas, sin red. `python vitrine.py verify` necesita además Playwright y un navegador basado en Chromium.

> **Tiempo.** El ejemplo se compila en unos dos segundos en un portátil y renderiza 33.792 triángulos en cuatro imágenes. La primera tienda completa a partir de un encargo lleva decenas de minutos, casi todos de decisiones de diseño, no de compilación.

<a name="package"></a>
## 🧩 6. Qué hay en el paquete

| Ruta | Función |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | La habilidad: disparadores, reglas, flujo, puertas de calidad |
| [`vitrine/README.md`](vitrine/README.md) | Guía del motor: parches, vistas, comandos |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | Adaptadores por agente, todos apuntando a `SKILL.md` |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | Compilación, auditoría de activos, comprobación en navegador |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | Lista de luz, materiales y acabado |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Copias listas para Codex y Claude Code |

<a name="wire"></a>
## 🔌 7. Conectar tu producto

Un producto es una función. Incluye la cabecera, describe superficies y compila.

```cpp
#include "engine/vitrine.hpp"
using vitrine::V;

void product(vitrine::Scene& s) {
  s.patch("body", 128, 96, 0xC08A2E, 0.30, 0.92,   // id, segments, sRGB, roughness, metalness
          V{0,0,0}, V{0,0,0}, V{1,0,0}, 0,          // pivot, travel, axis, angle
          [](double u, double v) {                  // P(u,v) -> a point on the surface
            double a = u * vitrine::tau, r = 0.29 + 0.31 * sin(vitrine::pi * pow(v, 0.72));
            return V{r * cos(a), -0.95 + 1.78 * v, -r * sin(a)};
          });
}
```

Las vistas son datos, no código:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

Y la página es tuya: el visor solo dibuja.

```html
<canvas id="vessel" style="width:100%;height:58vh"></canvas>
<script src="generated/scene.js"></script>
<script src="engine/viewer.js"></script>
<script>
  const view = vitrine(document.querySelector('#vessel'));
  view.setColors({body: '#3E7F6E'});   // a finish
  view.open();                          // the reveal, eased, no jump
</script>
```

<a name="check"></a>
## 🧪 8. Comprobar antes de publicar

| Comando | Qué rechaza |
| --- | --- |
| `vitrine build` | Código ausente, parche inválido, normal no unitaria, malla vacía |
| `vitrine audit` | Render obsoleto o ausente, imagen en blanco, imagen que la compilación no produjo, imagen incrustada, archivo fuera de presupuesto |
| `vitrine verify` | Lienzo fuera de la primera pantalla, dibujos que no coinciden con la escena C++, arrastre que no gira, cambio de acabado roto, respaldo ausente |

`journey.json` describe el camino del visitante; el comprobador lo recorre y demuestra que cada imagen vino de la compilación.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **Si una comprobación falla, la compilación no está terminada.** Arregla el código, no la comprobación. Borrar una comprobación para salir en verde es lo único que la habilidad prohíbe sin matices.

<a name="notes"></a>
## ⚠️ 9. Antes de empezar

- El gasto de tokens es real: una tienda completa es una conversación larga con un agente.
- Revisa lo que escribe el agente antes de ejecutarlo. `build.py` compila y ejecuta C++ en tu máquina.
- La tienda de ejemplo es una demostración: precios, cesta y pago son ilustrativos.
- La vista en vivo necesita WebGL 2. Sin él la página muestra el PNG renderizado, y por eso el render nunca es opcional.
- El renderizado por software (navegador sin GPU, máquina virtual) es lento por naturaleza: el informe de tiempo por fotograma dice qué hizo esa máquina, no qué hará tu portátil.

<a name="languages"></a>
## 🌍 10. Funciona en cualquier idioma

Puedes encargar la habilidad en cualquier idioma, incluidos dialectos y jerga mezclada. El agente responde en tu idioma, escribe en inglés cada archivo, identificador, comentario y documento del repositorio, y convierte el término local en la decisión de producto correcta en vez de en una traducción literal. Este README se publica en trece idiomas; la edición inglesa es la referencia si alguna vez discrepan.

<a name="files"></a>
## 📁 11. Contenido del repositorio

```
VITRINE/
├── VITRINE-SKILL.zip          el paquete listo para adjuntar a un agente
├── vitrine/                   los mismos archivos, legibles
│   ├── SKILL.md               la habilidad: disparadores, reglas, flujo, puertas
│   ├── README.md              guía del motor
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        copia para Codex
│   └── .claude/skills/        copia para Claude Code
├── examples/                  six worked sites and products
│   ├── gelato/                a storefront that builds a cup
│   ├── portfolio/             four plates and one sphere
│   ├── sections/              a concrete frame, floor by floor
│   ├── cartesian/             a chair that assembles itself
│   ├── ember/                 a candle that burns down
│   └── lattice/               a ring cut two ways
│       ├── product.cpp        parametric surfaces, materials, motion
│       ├── views.json         hero and the catalogue views
│       ├── index.html         the storefront
│       ├── journey.json       the path verify.py walks
│       └── design.md          concept, alternatives, gate, grade
├── assets/                    identidad SVG y capturas del build
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. Créditos y derechos

- Este proyecto es un fork de la habilidad **Saql** de **Python Arabic** — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — y conserva su licencia MIT sin cambios en [`LICENSE`](LICENSE).
- Las cinco tiendas de demostración que el autor original publicó en [3d.pythonation.com](https://3d.pythonation.com) son su trabajo. Sus imágenes y enlaces siguen atribuidos a él y no se modifican aquí.
- Los diagramas y marcas de [`assets/`](assets/) son SVG generados en este repositorio. El banner y las capturas son renders de los productos de [`examples/`](examples/), producidos por `vitrine/engine/render.cpp`.
- Publicado bajo **licencia MIT**. Ver [`LICENSE`](LICENSE).

---

**Una regla por encima de todas:** si la imagen no se puede volver a renderizar desde el código en otro ángulo, no pertenece a la tienda.

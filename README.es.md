<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: tiendas 3D interactivas hechas solo con código" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md"><b>Español</b></a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: tiendas 3D interactivas… solo con código

**📺 El episodio en YouTube: [míralo en el canal Python Arabic](https://youtu.be/JKZITJka0wk)**

¿Has visto una tienda en la que la pieza se abre delante de ti, gira con el ratón y cambia de color con un clic? Nada de esas páginas lo dibujó un generador de imágenes o de vídeo. Cada modelo está escrito en <bdi>C++</bdi>, y el navegador lo muestra en vivo con WebGL 2.

Este repositorio es lo que prometimos en el episodio:

- El paquete de la skill «Saql» exactamente como lo adjuntamos a Codex en el episodio: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Los mismos archivos, abiertos en la carpeta [`skill/`](skill/) para que los leas antes de usarlos.
- Un ejemplo pequeño listo para probar en tu máquina: una lámpara de tres superficies en la carpeta [`example/`](example/).
- Los enlaces de las cinco tiendas del episodio para que las pruebes tú mismo.

## 📑 Contenido

1. [Prueba las tiendas tú mismo](#stores)
2. [¿Qué es «Saql»?](#what)
3. [Empezar en Codex como en el episodio](#codex)
4. [Publica tu tienda en Hostinger con Hostinger Connector](#hostinger)
5. [La misma skill con un agente gratuito: OpenCode](#opencode)
6. [Prueba el ejemplo pequeño en tu máquina](#example)
7. [Antes de empezar](#notes)
8. [Contenido del repositorio](#files)
9. [Derechos](#rights)
10. [Apoya el contenido](#support)

<a name="stores"></a>
## 🛍️ 1. Prueba las tiendas tú mismo

<p align="center"><img src="images/stores.jpg" alt="Las cinco tiendas" width="100%"></p>

| Tienda | Qué pruebas en ella | Enlace |
| --- | --- | --- |
| Luqayma | El dulce se abre y el relleno se estira; arrastra para girarlo y cambia de sabor | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | El zapato se descompone en sus piezas y personalizas un zapato y no el otro | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Cambia los colores del altavoz y observa los reflejos y las sombras | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Una experiencia de sonido generada con código: activa y desactiva el aislamiento | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Elige el sabor, agita la botella para que las dos capas se mezclen y luego haz clic para que se separen | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Todas las tiendas en una página: [3d.pythonation.com](https://3d.pythonation.com)

Y la tienda que Codex construyó delante de ti en el episodio y luego publicó con Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Estas son tiendas de demostración: los precios y el carrito son solo para mostrar y no hay pago real. El sonido de «Mawj One» es una simulación, no una prueba real del aislamiento del altavoz.

<a name="what"></a>
## 🧠 2. ¿Qué es «Saql»?

Una skill es un conjunto de instrucciones y un motor pequeño que un agente de código (Codex, Claude Code u OpenCode) lee antes de empezar. Su primera regla es simple: **ningún generador de imágenes en ninguna etapa.** Cada imagen y cada modelo de la página sale de código <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Cómo se construye la página" width="100%"></p>

1. El agente escribe `product.cpp` y describe allí el producto como superficies matemáticas: la forma de cada pieza, su material y su color, y el eje sobre el que se mueve.
2. Ejecuta `python build.py`, que compila y ejecuta el código, valida la malla y renderiza las imágenes fijas con el renderizador <bdi>C++</bdi> de `engine/render.cpp`.
3. La salida es el archivo de modelos `generated/scene.js` y las imágenes PNG para la página y las opciones de color.
4. `engine/viewer.js` muestra ese mismo modelo en vivo en el navegador con WebGL 2: girar, abrir, cambiar colores.
5. `audit.py` demuestra que cada imagen del sitio salió de la compilación, y `verify.py` abre la página en ancho de escritorio y de móvil y recorre el camino hasta el carrito.

<a name="codex"></a>
## 🚀 3. Empezar en Codex como en el episodio

<p align="center"><img src="images/codex.jpg" alt="Adjuntar la skill en Codex y pedir una tienda de lámparas" width="70%"></p>

1. Descarga [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) de este repositorio.
2. Abre un proyecto nuevo y vacío en [Codex](https://openai.com/codex/).
3. Adjunta el archivo y escribe tu petición, aunque sean dos palabras: «tienda de lámparas».
4. Espera a que termine la compilación y abre la vista previa local para probar la tienda.

Hay una segunda forma: copia el contenido de la carpeta [`skill/`](skill/) en la raíz de tu proyecto. Encontrarás `AGENTS.md` para Codex, `CLAUDE.md` para Claude Code y `GEMINI.md`, todos apuntando a `SKILL.md`. También tiene una copia lista de la skill en `.agents/skills/saql` y `.claude/skills/saql`.

**Lo que necesitas en tu máquina:** Python 3 y un compilador <bdi>C++17</bdi> como g++, clang++ o MSVC. Para indicar un compilador concreto, usa la variable `CXX`. Sin bibliotecas externas y sin descargas. Solo la comprobación automática de `verify.py` necesita Playwright.

**Tiempo:** en el episodio Codex trabajó alrededor de media hora hasta que salió la primera versión completa, así que no tengas prisa.

<a name="hostinger"></a>
## 🔌 4. Publica tu tienda en Hostinger con Hostinger Connector

**🎁 Campaña de Año Nuevo de Hostinger: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), y usa el código `PYTHONARABIC10` para un descuento extra.**

<p align="center"><img src="images/connector.jpg" alt="El comando de conexión desde el panel de Hostinger" width="100%"></p>

1. Desde el panel hPanel abre **Dev tools**, luego **API** y luego **Connect your tools**.
2. Elige tu agente (en el episodio elegimos Codex), luego **Manual setup**, y copia el comando de conexión. Este es el comando que nos mostró:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Ejecuta el comando (en el episodio lo pegamos en la propia conversación de Codex) y aprueba el inicio de sesión desde la página de Hostinger en el navegador. No necesitas copiar ninguna clave de API.
4. Comprueba que la conexión funciona: pide a Codex «muestra los dominios de mi cuenta».
5. Pide la publicación: «publica la tienda de lámparas en un subdominio de mi dominio».
6. Para cambiarlo después: pide el cambio a Codex y revísalo, y luego dile «sube la actualización al sitio».

<p align="center"><img src="images/before_after.jpg" alt="Antes y después de la actualización" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. La misma skill con un agente gratuito: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat de OpenCode" width="100%"></p>

Al final del episodio dimos el mismo paquete a [OpenCode](https://opencode.ai) con un modelo gratuito (DeepSeek V4.1 Flash de la lista OpenCode Free), y construyó una tienda nueva entera: «Dar Al-Bariwat». El método es el mismo: adjunta el archivo y escribe tu petición.

> ⚠️ **Aviso:** esta skill puede consumir muchos tokens y puede agotar la cuota gratuita diaria.

<a name="example"></a>
## 🧪 6. Prueba el ejemplo pequeño en tu máquina

<p align="center"><img src="images/example_lamp.jpg" alt="El ejemplo de la lámpara" width="100%"></p>

En la carpeta [`example/`](example/) hay una lámpara de tres superficies (pantalla, pie y base) y una página con un visor en vivo: arrastra para girarla, elige el color de la pantalla y ábrela. Junta los archivos de la skill y el ejemplo en una carpeta, y luego compila y ejecuta:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Luego abre `http://localhost:8000` en el navegador. En Windows, copia el contenido de `skill` y los archivos de `example` a una carpeta nueva como prefieras y ejecuta los dos últimos comandos.

Probamos este ejemplo en Linux con g++ y Python 3: la compilación produce `generated/hero.png` y dos imágenes para los dos colores, y la página funciona con WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Antes de empezar

- El consumo de tokens es alto, sobre todo con modelos gratuitos.
- La compilación puede tardar, y revisa lo que escribe el agente antes de ejecutarlo en tu máquina.
- Las tiendas de aquí son demostraciones: los precios y el carrito son solo para mostrar y no hay pago real.
- La vista en vivo necesita un navegador con WebGL 2. Si no está disponible, la imagen renderizada se queda en su lugar.

<a name="files"></a>
## 📁 8. Contenido del repositorio

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   el paquete tal como lo adjuntamos en el episodio
├── skill/                          el mismo paquete, abierto para leer
│   ├── SKILL.md                    las instrucciones de la skill
│   ├── README.md                   la guía del motor y de la verificación
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        compilación y renderizado
│   ├── audit.py · verify.py        comprobaciones de recursos y de página
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        copia para Codex
│   └── .claude/skills/saql/        copia para Claude Code
├── example/                        el ejemplo de la lámpara
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Derechos

- El episodio está patrocinado por Hostinger (una colaboración pagada).
- Codex es una herramienta de OpenAI y OpenCode es un proyecto de código abierto; cada uno tiene sus condiciones.
- Los archivos de este repositorio están bajo la licencia MIT (ver [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Apoya el contenido

- Dale una ⭐ al repositorio si te sirvió, y abre un Issue si encuentras un error o tienes una mejora.
- Apoya el canal en [Patreon](https://www.patreon.com/pythonation) o [PayPal](https://www.paypal.me/pythonation).
- Síguenos: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

¿Qué tienda vas a construir primero? Cuéntanoslo en los comentarios del episodio.

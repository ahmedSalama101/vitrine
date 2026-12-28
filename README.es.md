<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: tiendas 3D interactivas hechas solo con código" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md"><b>Español</b></a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: tiendas 3D interactivas, hechas con código

Vitrine es una skill para agentes de programación. La adjuntas, describes la tienda en una línea, y escribe el producto como geometría en C++, renderiza las imágenes con su propio motor y te entrega una página donde el producto gira, se abre y cambia de color en WebGL 2.

## Contenido

1. [Qué es Vitrine](#what)
2. [Demos en vivo](#demos)
3. [Instalación](#install)
4. [Cómo se usa](#use)
5. [Qué construye](#builds)
6. [Cómo funciona la compilación](#how)
7. [Estructura del proyecto](#layout)
8. [Comprobar el resultado](#check)
9. [Idiomas](#languages)
10. [Licencia](#license)

<a name="what"></a>
## 1. 1. Qué es Vitrine

- **Geometría, no imágenes.** El producto es una función en C++: puntos, triángulos, materiales y luces. La compilación lo compila y renderiza las imágenes.
- **Un comando.** `python build.py` compila la escena, renderiza cada imagen que necesita la página y escribe el JavaScript que corre en el navegador.
- **Interactiva por defecto.** La misma geometría se dibuja en vivo en WebGL 2: arrastra para girar, pulsa para abrir, cambia un color o un sabor.
- **Determinista.** El mismo código da el mismo hash de compilación y las mismas imágenes, siempre, en cualquier máquina.
- **Sin servicios externos.** Sin cuentas, sin claves de API, sin fuentes ni librerías descargadas de internet.

<a name="demos"></a>
## 2. 2. Demos en vivo

Tres tiendas hechas con esta skill, funcionando desde este repositorio en GitHub Pages:

| Demo | Qué puedes hacer | Enlace |
| --- | --- | --- |
| Heladería | Tres bolas se montan delante de ti: arrastra para girar el vaso, cambia el sabor, añade una bola | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| Portafolio | Un índice de estudio donde cada proyecto es un objeto que giras y abres | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| Construcción | La estructura antes de los acabados: pulsa construir y los pisos caen uno a uno | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

Las tres en una página: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. Instalación

Necesitas Python 3.10 o superior, un compilador de C++ (`g++`, `clang++` o MSVC) y un navegador con WebGL 2. Nada más.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

O descarga `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip` de este repositorio y descomprímelo. El zip contiene la carpeta de la skill tal cual.

<a name="use"></a>
## 4. 4. Cómo se usa

Adjunta la carpeta `skill/`, o el zip, a tu agente de programación y describe la tienda en una línea.

**Codex** — adjunta la carpeta en un proyecto nuevo y escribe:

```
متجر أباجورة
```

**Claude Code** — pon `skill/` en el proyecto y escribe lo mismo.

**OpenCode** — la misma skill, la misma línea, modelo gratuito.

El agente lee la skill, escribe `product.cpp`, ejecuta la compilación y te da una página que puedes abrir.

<a name="builds"></a>
## 5. 5. Qué construye

| Archivo | Qué es |
| --- | --- |
| `product.cpp` | El producto como geometría: una función que llena la escena de piezas, materiales y luces |
| `views.json` | La cámara de cada imagen que necesita la página |
| `build.py` | La compilación: compila el C++, renderiza las imágenes y escribe la escena para el navegador |
| `engine/` | El motor de render en C++ y el visor en JavaScript |
| `generated/` | Las imágenes, la escena y el informe que escribe la compilación |

<a name="how"></a>
## 6. 6. Cómo funciona la compilación

<p align="center"><img src="images/how_it_works.jpg" alt="Cómo se construye una página de Vitrine" width="100%"></p>

1. **Prompt.** Escribes la tienda en una línea, la skill lee la carpeta y elige la maqueta.
2. **`product.cpp`.** El producto se escribe como geometría: una lámpara, un vaso, una estructura, hecha de puntos y triángulos.
3. **`python build.py`.** La compilación compila el C++, renderiza cada imagen de la página y escribe el archivo de escena.
4. **`viewer.js`.** El navegador dibuja la misma geometría en WebGL 2: arrastra para girar, pulsa para abrir, elige un color.

<a name="layout"></a>
## 7. 7. Estructura del proyecto

```
vitrine/
├─ skill/            la skill que adjuntas a tu agente
│  ├─ SKILL.md       el flujo que sigue el agente
│  ├─ build.py       la compilación
│  ├─ engine/        el motor y el visor
│  ├─ references/    notas de dirección de arte y puntuación
│  └─ agents/        adaptadores para Codex, Claude Code y OpenCode
├─ example/          el proyecto mínimo: una lámpara y tres imágenes
├─ images/           las imágenes de este README
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   la skill, lista para adjuntar
```

<a name="check"></a>
## 8. 8. Comprobar el resultado

```bash
cd example
python ../skill/build.py     # compila la escena y las imágenes
python ../skill/audit.py     # comprueba que cada imagen que pide la página existe y coincide con la compilación
python ../skill/verify.py    # abre la página en un navegador y comprueba que la escena se dibuja
```

`build.py` imprime un informe: el hash, las piezas, el número de vértices y triángulos, y el tamaño y el hash de cada imagen escrita.

<a name="languages"></a>
## 9. 9. Idiomas

Este README existe en 14 idiomas: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. La barra superior de cada archivo cambia entre ellos, y todas las versiones cubren las mismas secciones.

La skill responde en el idioma en que le escribes. Los comandos, los nombres de archivo y el código se quedan como están.

<a name="license"></a>
## 10. 10. Licencia

MIT. Ver [LICENSE](LICENSE).

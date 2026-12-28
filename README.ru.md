<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: интерактивные 3D-магазины, собранные из одного кода" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md"><b>Русский</b></a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md">한국어</a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: интерактивные 3D-магазины… только из кода

**📺 Выпуск на YouTube: [смотреть на канале Python Arabic](https://youtu.be/JKZITJka0wk)**

Видели магазин, где товар раскрывается перед вами, вращается мышью и меняет цвет по щелчку? Ничего на этих страницах не нарисовано генератором изображений или видео. Каждая модель написана на <bdi>C++</bdi>, а браузер показывает её вживую через WebGL 2.

Этот репозиторий — то, что мы обещали в выпуске:

- Пакет навыка «Saql» ровно таким, каким мы приложили его к Codex в выпуске: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- Те же файлы, открытые в папке [`skill/`](skill/), чтобы вы прочитали их до использования.
- Небольшой пример, готовый к запуску на вашей машине: лампа из трёх поверхностей в папке [`example/`](example/).
- Ссылки на пять магазинов из выпуска, чтобы попробовать самому.

## 📑 Содержание

1. [Попробуйте магазины сами](#stores)
2. [Что такое «Saql»?](#what)
3. [Начать в Codex, как в выпуске](#codex)
4. [Опубликовать магазин на Hostinger через Hostinger Connector](#hostinger)
5. [Тот же навык с бесплатным агентом: OpenCode](#opencode)
6. [Попробовать маленький пример на своей машине](#example)
7. [Перед началом](#notes)
8. [Состав репозитория](#files)
9. [Права](#rights)
10. [Поддержать работу](#support)

<a name="stores"></a>
## 🛍️ 1. Попробуйте магазины сами

<p align="center"><img src="images/stores.jpg" alt="Пять магазинов" width="100%"></p>

| Магазин | Что в нём попробовать | Ссылка |
| --- | --- | --- |
| Luqayma | Сладость раскрывается и начинка тянется; тяните, чтобы повернуть, и меняйте вкусы | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | Кроссовок разбирается на части, и вы настраиваете один кроссовок, но не второй | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | Меняйте цвета колонки и следите за отражениями и тенями | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | Звуковой опыт, созданный кодом: включайте и выключайте изоляцию | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | Выберите вкус, встряхните флакон, чтобы два слоя смешались, затем нажмите — и они разделятся | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

Все магазины на одной странице: [3d.pythonation.com](https://3d.pythonation.com)

И магазин, который Codex построил на ваших глазах в выпуске, а затем опубликовал через Hostinger: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> Это демонстрационные магазины: цены и корзина только для показа, реальной оплаты нет. Звук «Mawj One» — симуляция, а не настоящая проверка изоляции колонки.

<a name="what"></a>
## 🧠 2. Что такое «Saql»?

Навык — это набор инструкций и небольшой движок, которые агент-программист (Codex, Claude Code или OpenCode) читает перед началом. Первое правило простое: **никакого генератора изображений ни на одном этапе.** Каждая картинка и каждая модель на странице выходят из кода <bdi>C++</bdi>.

<p align="center"><img src="images/how_it_works.jpg" alt="Как строится страница" width="100%"></p>

1. Агент пишет `product.cpp` и описывает там товар математическими поверхностями: форму каждой части, её материал и цвет и ось, вокруг которой она движется.
2. Он запускает `python build.py`: тот компилирует и выполняет код, проверяет сетку и отрисовывает статичные изображения движком <bdi>C++</bdi> в `engine/render.cpp`.
3. На выходе — файл моделей `generated/scene.js` и PNG-изображения для страницы и вариантов цвета.
4. `engine/viewer.js` показывает ту же модель вживую в браузере через WebGL 2: вращать, открывать, менять цвета.
5. `audit.py` доказывает, что каждое изображение на сайте вышло из сборки, а `verify.py` открывает страницу в ширине десктопа и телефона и проходит путь до корзины.

<a name="codex"></a>
## 🚀 3. Начать в Codex, как в выпуске

<p align="center"><img src="images/codex.jpg" alt="Прикрепляем навык в Codex и просим магазин ламп" width="70%"></p>

1. Скачайте [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip) из этого репозитория.
2. Откройте новый пустой проект в [Codex](https://openai.com/codex/).
3. Прикрепите файл и напишите запрос, даже если это два слова: «магазин ламп».
4. Дождитесь конца сборки, затем откройте локальный просмотр и попробуйте магазин.

Есть второй способ: скопируйте содержимое папки [`skill/`](skill/) в корень проекта. Там вы найдёте `AGENTS.md` для Codex, `CLAUDE.md` для Claude Code и `GEMINI.md`, все они указывают на `SKILL.md`. Там же лежит готовая копия навыка в `.agents/skills/saql` и `.claude/skills/saql`.

**Что нужно на машине:** Python 3 и компилятор <bdi>C++17</bdi>, например g++, clang++ или MSVC. Чтобы указать конкретный компилятор, задайте переменную `CXX`. Никаких внешних библиотек и загрузок. Только автоматическая проверка в `verify.py` требует Playwright.

**Время:** в выпуске Codex работал около получаса, пока не вышла первая полная версия, так что не спешите.

<a name="hostinger"></a>
## 🔌 4. Опубликовать магазин на Hostinger через Hostinger Connector

**🎁 Новогодняя кампания Hostinger: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), и используйте код `PYTHONARABIC10` для дополнительной скидки.**

<p align="center"><img src="images/connector.jpg" alt="Команда подключения из панели Hostinger" width="100%"></p>

1. В панели hPanel откройте **Dev tools**, затем **API**, затем **Connect your tools**.
2. Выберите своего агента (в выпуске мы выбрали Codex), затем **Manual setup**, и скопируйте команду подключения. Вот команда, которую нам показали:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. Выполните команду (в выпуске мы вставили её прямо в беседу с Codex), затем подтвердите вход на странице Hostinger в браузере. Копировать ключ API не нужно.
4. Убедитесь, что связь работает: попросите Codex «покажи домены в моём аккаунте».
5. Попросите публикацию: «опубликуй магазин ламп на поддомене моего домена».
6. Чтобы изменить позже: попросите изменение у Codex и проверьте его, затем скажите «отправь обновление на сайт».

<p align="center"><img src="images/before_after.jpg" alt="До и после обновления" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. Тот же навык с бесплатным агентом: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="Dar Al-Bariwat от OpenCode" width="100%"></p>

В конце выпуска мы отдали тот же пакет [OpenCode](https://opencode.ai) с бесплатной моделью (DeepSeek V4.1 Flash из списка OpenCode Free), и он построил целый новый магазин: «Dar Al-Bariwat». Способ тот же: прикрепите файл и напишите запрос.

> ⚠️ **Внимание:** этот навык может израсходовать много токенов и исчерпать бесплатную дневную квоту.

<a name="example"></a>
## 🧪 6. Попробовать маленький пример на своей машине

<p align="center"><img src="images/example_lamp.jpg" alt="Пример с лампой" width="100%"></p>

В папке [`example/`](example/) лежит лампа из трёх поверхностей (абажур, стойка и основание) и страница с живым просмотром: тяните, чтобы вращать, выберите цвет абажура, затем откройте. Сложите файлы навыка и пример в одну папку, затем соберите и запустите:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

Затем откройте `http://localhost:8000` в браузере. В Windows скопируйте содержимое `skill` и файлы `example` в новую папку как вам удобно и выполните две последние команды.

Мы проверили этот пример на Linux с g++ и Python 3: сборка даёт `generated/hero.png` и два изображения для двух цветов, а страница работает на WebGL 2.

<a name="notes"></a>
## ⚠️ 7. Перед началом

- Расход токенов большой, особенно с бесплатными моделями.
- Сборка может идти долго; читайте, что пишет агент, прежде чем запускать это на своей машине.
- Магазины здесь демонстрационные: цены и корзина только для показа, реальной оплаты нет.
- Живой просмотр требует браузера с WebGL 2. Если его нет, отрисованное изображение остаётся на месте.

<a name="files"></a>
## 📁 8. Состав репозитория

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   пакет ровно таким, каким мы приложили его в выпуске
├── skill/                          тот же пакет, открытый для чтения
│   ├── SKILL.md                    инструкции навыка
│   ├── README.md                   руководство по движку и проверке
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        сборка и отрисовка
│   ├── audit.py · verify.py        проверки ресурсов и страницы
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        копия для Codex
│   └── .claude/skills/saql/        копия для Claude Code
├── example/                        пример с лампой
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. Права

- Выпуск спонсируется Hostinger (платное партнёрство).
- Codex — инструмент OpenAI, OpenCode — проект с открытым исходным кодом; у каждого свои условия.
- Файлы этого репозитория распространяются по лицензии MIT (см. [`LICENSE`](LICENSE)).

<a name="support"></a>
## 🤝 10. Поддержать работу

- Поставьте ⭐ репозиторию, если он помог, и откройте Issue, если нашли ошибку или есть улучшение.
- Поддержите канал на [Patreon](https://www.patreon.com/pythonation) или [PayPal](https://www.paypal.me/pythonation).
- Подписывайтесь: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

Какой магазин вы построите первым? Напишите нам в комментариях к выпуску.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="VITRINE — 코드로 그리는 지오메트리" width="100%">
  </picture>
</p>

<p align="center"><sub>
<a href="README.md">English</a> · <a href="README.ar.md">العربية</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md"><b>한국어</b></a> · <a href="README.hi.md">हिन्दी</a>
</sub></p>

# 🛠️ VITRINE: 코드만으로 세워지는 3D 스토어

**VITRINE는 적힌 설명을 실제로 동작하는 3D 스토어프런트로 바꾸고, 그 모든 픽셀은 C++로 작성된 렌더러에서 나옵니다. 이미지 생성기는 어느 단계에도 끼지 않습니다.**

제품을 설명하면 에이전트가 `product.cpp`를 씁니다. 그 안에서 형체는 수학적 곡면으로 서술됩니다. 각 부분의 모양, 재질, 어느 축으로 도는지까지. 빌드 단계가 그 소스를 컴파일하고, 카탈로그 이미지를 당신의 기계에서 렌더링하고, 브라우저가 WebGL 2로 실시간 표시할 씬 파일을 씁니다. 끌어서 돌리고, 두 손가락으로 확대하고, 마감을 바꾸고, 뚜껑을 엽니다.

네트워크에서 받아오는 것도, 모델이 생성하는 것도 없고, 이미지는 기계를 떠나지 않습니다.

- 에이전트에 첨부할 수 있는 스킬 패키지: [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip).
- 같은 파일을 그대로 읽기: [`vitrine/`](vitrine/).
- [`examples/`](examples/)에 예제 여섯 개: 아이스크림 가게, 포트폴리오, 건설회사가 완성된 사이트로, 그리고 스스로 조립되는 의자, 다 타버리는 양초, 두 가지 컷의 반지.

> **데모에 대한 솔직한 메모.** 예제의 가격, 장바구니, 결제는 설명용이며 실제로 청구되거나 배송되지 않습니다. 위 배너를 포함한 모든 제품 이미지는 `python build.py` 실행 중에 `vitrine/engine/render.cpp`가 렌더링한 것입니다.

## 📑 목차

1. [읽기 전에 보기](#see)
2. [VITRINE이란](#what)
3. [씬이 이미지가 되기까지](#stack)
4. [엔진이 하는 일](#engine)
5. [다섯 단계로 시작하기](#start)
6. [패키지 안에 있는 것](#package)
7. [내 제품 연결하기](#wire)
8. [내보내기 전에 검사하기](#check)
9. [시작하기 전에](#notes)
10. [어떤 언어로도 동작합니다](#languages)
11. [저장소 구성](#files)
12. [크레딧과 권리](#rights)

<a name="see"></a>
## 🖼️ 1. 읽기 전에 보기

이 저장소에는 완성된 사이트가 세 개 있습니다. 가게, 포트폴리오, 회사 페이지. 모두 리눅스에서 `g++`로 빌드되고 감사를 통과했으며 1440 px와 390 px에서 끝까지 검증되었습니다. 아래 이미지는 그 실행 결과이고, 목업이 아닙니다.

### 스킬 자체로 만든 세 개의 완성 사이트

각 사이트는 전 과정을 지났습니다. 사이트 유형, 글로 쓴 콘셉트, 아트 디렉션, 구축, `build` / `audit` / `verify`, 그리고 점수가 매겨진 비평. 아래에 손으로 그린 것도, 모델이 생성한 것도 없습니다. 모든 이미지는 해당 예제의 `product.cpp`에 있는 C++ 지오메트리의 렌더입니다.

| 유형 | 아이디어 | 움직이는 것 | 파일 |
| --- | --- | --- | --- |
| **가게**<br><sub>Gelato</sub> | 눈앞에서 만들어지는 컵. 고른 맛은 스쿱의 색**과 모양**을 바꾸고, 스쿱 수를 늘리면 정말로 세 번째 스쿱이 자기 기울기와 함께 더해집니다. | 맛 버튼, 스쿱 슬라이더, 장바구니에 담기 | [`examples/gelato`](examples/gelato) · <img src="assets/gelato.png" width="220" alt="아이스크림 가게"> |
| **포트폴리오**<br><sub>Index</sub> | 네 개의 판과 하나의 구. 닫으면 하나의 조각이고, 열면 각 판이 인덱스의 프로젝트가 됩니다. 조용하고 편집적인 태도, 가격도 장바구니도 없습니다. | 끌어서 회전, 스페이스로 인덱스 열기, 행이 분리를 이끕니다 | [`examples/portfolio`](examples/portfolio) · <img src="assets/portfolio.png" width="220" alt="포트폴리오 사이트"> |
| **회사**<br><sub>Sections</sub> | 현장이 짓는 순서대로 도착하는 콘크리트 골조. 여섯 개 층판이 바닥에 쌓여 있고, 네 개 기둥이 서 있고, 도색한 코어가 제자리에 있습니다. 빌드를 누르면 층이 차례로 올라갑니다. | 골조 세우기, 끌어서 회전, 층 카운터 | [`examples/sections`](examples/sections) · <img src="assets/sections.png" width="220" alt="건설회사 사이트"> |

각 예제 폴더에는 `product.cpp`(지오메트리), `views.json`(카메라), `journey.json`(검증기가 걷는 경로), `design.md`(글로 쓴 콘셉트, 버린 대안, 고유성 게이트, 점수)가 들어 있습니다. 이 네 파일을 이 패키지의 사본에 복사하고 `python3 build.py && python3 audit.py && python3 verify.py`를 실행하면 같은 수치가 재현됩니다.

| 예제 | 삼각형 | 빌드 | 가장 느린 프레임(1440) | 자체 점수 |
| --- | --- | --- | --- | --- |
| Gelato | 52,752 | 2.30초 | 89.7 ms | 78 / 100 |
| Portfolio | 41,616 | 3.41초 | 78.0 ms | 79 / 100 |
| Sections | 79,904 | 2.72초 | 193.0 ms | 82 / 100 |

<sub>소프트웨어 GL, 한 대의 기계. 실제 GPU는 훨씬 빠릅니다. 추정이 아니라 측정한 수치입니다.</sub>

<p align="center">
  <img src="assets/example-desktop.png" alt="예제 가게 1440 px" width="100%">
  <img src="assets/example-mobile.png" alt="예제 가게 390 px" width="42%">
</p>

<p align="center"><sub>이전 예제는 그대로 둡니다. 열여섯 개 부품으로 된 의자 <b>Cartesian</b>, 한 번의 평행 이동으로 초가 줄어드는 <b>Ember No. 3</b>, 같은 소스에서 두 가지 컷을 내는 <b>Lattice</b>. 모든 부품이 자기 이동량과 축을 지니므로 하나의 진행 값이 쌓인 부품을 제자리까지 데려갑니다.</sub></p>

<a name="what"></a>
## 🧠 2. VITRINE이란

스킬은 에이전트가 시작 전에 읽는 지시의 묶음입니다. VITRINE의 첫 지시는 단호합니다. **제품 이미지는 생성하지 않고 렌더링합니다.** 모든 면, 모든 하이라이트, 모든 그림자가 소스 코드로 읽을 수 있는 지오메트리에서 계산됩니다.

이것은 모호한 요청에 대한 에이전트의 행동을 바꿉니다. 램프 사진을 집어올 수 없습니다. 갓은 원뿔, 기둥은 원기둥, 받침은 사발이며, 방문자가 열면 갓이 Y축을 따라 올라간다고 결정해야 합니다. 그 결정이 곧 디자인입니다.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/pipeline-dark.svg">
    <img src="assets/pipeline-light.svg" alt="다섯 단계: 브리프, 제품 소스, 빌드, 렌더, 스토어프런트" width="100%">
  </picture>
</p>

| 단계 | 그 뒤에 존재하는 것 |
| --- | --- |
| 브리프 | 제품 결정: 형태, 마감, 보여줄 가치가 있는 단 하나의 디테일 |
| `product.cpp` | 재질, 움직임, 회전점 데이터를 지닌 파라메트릭 곡면 |
| `python build.py` | 컴파일되고 검증되고 해시되어 PNG로 그려진 메시 |
| `generated/` | 브라우저용 `scene.js`와 뷰마다 하나의 PNG |
| 스토어프런트 | 실시간 씬, 마감 전환, 장바구니, 키보드와 터치 |

<a name="stack"></a>
## ⚙️ 3. 씬이 이미지가 되기까지

렌더러는 의존성이 없는 단일 C++17 파일입니다. 표준 입력으로 메시를 받고 표준 출력으로 RGBA 샘플을 돌려줍니다. 파이썬은 그 바이트를 무손실로 PNG 컨테이너에 담기만 합니다.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/render-stack-dark.svg">
    <img src="assets/render-stack-light.svg" alt="렌더 스택: 메시, 그림자 맵, 스튜디오 조명, 톤 커브, 해상" width="100%">
  </picture>
</p>

| 단계 | 하는 일 |
| --- | --- |
| 메시 | 각 패치를 평가하고 곡면 미분에서 법선을 계산 |
| 그림자 맵 | 키 라이트에서 2048² 깊이 패스, 4×4 PCF, 법선 오프셋 바이어스 |
| 조명 | GGX 스페큘러, 코사인 가중 조도, 사전 필터링된 환경 프로브 |
| 톤 | 필름 곡선과 sRGB 전달, 밴딩을 막는 정렬 디더 |
| 해상 | 슈퍼샘플링된 커버리지, 페이지를 위한 스트레이트 알파 출력 |

> **왜 중요한가.** 생성된 이미지는 그럴듯해 보이면서 틀릴 수 있습니다. 제품이 지오메트리로 존재하지 않을 수 있고, 빛이 어디서도 오지 않을 수 있고, 다른 각도로 다시 그릴 수 없습니다. 여기서는 각도, 마감, 애니메이션이 입력입니다. 한 줄을 바꾸면 카탈로그가 다시 만들어집니다.

<a name="engine"></a>
## 🎛️ 4. 엔진이 하는 일

**렌더.** 부드러운 가장자리의 그림자 맵, 금속과 유리를 위한 절차적 스튜디오 환경, 에너지 보존 BRDF, 필름 톤 매핑, 슈퍼샘플링된 가장자리, 고정 시드. 같은 소스는 언제나 같은 바이트를 만듭니다.

**뷰어.** 손가락 하나로 관성 회전, 두 손가락으로 확대, 휠로 확대, 화살표 키로 회전, 스페이스로 열고 닫기, `R`로 초기화. 마감 버튼은 `setColors`를 호출하고, 모든 변경은 렌더가 나온 것과 같은 씬 파일에서 다시 그려집니다.

**빌드.** 제품과 렌더러를 병렬로 컴파일하고, 각 패치를 검증하고(고유 id, 단위 법선, 유한한 정점, 올바른 인덱스), 뷰를 동시에 렌더링하고, 모든 자산의 크기와 SHA-256을 매니페스트에 기록합니다.

**검사.** `audit.py`는 파일이 없거나, 오래되었거나, 비었거나, 형식이 틀렸거나, 추적되지 않거나, 예산을 넘으면 실패합니다. `verify.py`는 실제 브라우저를 몹니다. 첫 뷰포트, C++ 씬과의 드로우 콜 일치, 물체를 반드시 움직여야 하는 드래그, 마감 전환, 뚜껑 애니메이션, 동작 줄이기, WebGL 없는 대체 화면.

<a name="start"></a>
## 🚀 5. 다섯 단계로 시작하기

1. 이 저장소에서 [`VITRINE-SKILL.zip`](VITRINE-SKILL.zip)을 내려받습니다.
2. 코딩 에이전트에서 빈 프로젝트를 엽니다([Codex](https://openai.com/codex/), Claude Code, OpenCode — 파일을 읽고 명령을 실행하는 에이전트면 무엇이든).
3. zip을 첨부하고 제품을 한두 줄로 설명합니다. *"뚜껑이 있는 놋쇠 그릇"*.
4. 빌드하게 두고, 로컬 미리보기를 열어 물체를 만져 봅니다.
5. 변경을 하나 요청합니다 — 마감, 카메라 각도, 더 느린 열림 — 그리고 카탈로그가 다시 만들어지는 것을 봅니다.

저장소에서 직접 같은 일을 하려면:

```bash
git clone https://github.com/USER/VITRINE.git
cd VITRINE
mkdir shop && cp -r vitrine/. shop/ && cp examples/cartesian/* shop/
cd shop
python vitrine.py build    # compile, validate, render
python vitrine.py audit    # prove the files on disk came from the build
python vitrine.py serve    # http://localhost:8000
```

그다음 `http://localhost:8000`을 엽니다. 윈도우에서는 `vitrine/`와 `examples/cartesian/`의 내용을 새 폴더에 복사하고 마지막 두 명령을 실행합니다.

**필요한 것:** 파이썬 3과 C++17 컴파일러(`g++`, `clang++`, MSVC. `CXX`로 선택). 라이브러리도, 다운로드도, 네트워크도 없습니다. `python vitrine.py verify`만 추가로 Playwright와 Chromium 기반 브라우저가 필요합니다.

> **시간.** 의자 예제는 노트북에서 약 2초에 빌드되고 72,288개 삼각형으로 여섯 뷰의 카탈로그를 렌더링합니다. 브리프에서 첫 완성 스토어프런트까지는 에이전트에서 몇 초가 아니라 수십 분이 걸립니다. 대부분은 컴파일이 아니라 디자인 결정입니다.

<a name="package"></a>
## 🧩 6. 패키지 안에 있는 것

| 경로 | 역할 |
| --- | --- |
| [`vitrine/SKILL.md`](vitrine/SKILL.md) | 스킬 본체: 트리거, 규칙, 작업 흐름, 품질 게이트 |
| [`vitrine/README.md`](vitrine/README.md) | 엔진 안내: 패치, 뷰, 빌드와 검사 명령 |
| [`vitrine/AGENTS.md`](vitrine/AGENTS.md) · [`CLAUDE.md`](vitrine/CLAUDE.md) · [`GEMINI.md`](vitrine/GEMINI.md) | 각 에이전트용 어댑터, 모두 `SKILL.md`를 가리킵니다 |
| [`vitrine/engine/`](vitrine/engine/) | `vitrine.hpp`, `render.cpp`, `viewer.js` |
| [`vitrine/build.py`](vitrine/build.py) · [`audit.py`](vitrine/audit.py) · [`verify.py`](vitrine/verify.py) | 빌드, 자산 감사, 브라우저 검사 |
| [`vitrine/references/studio-finish.md`](vitrine/references/studio-finish.md) | 조명, 재질, 마감 점검표 |
| [`vitrine/.agents/skills/`](vitrine/.agents/skills/) · [`vitrine/.claude/skills/`](vitrine/.claude/skills/) | Codex와 Claude Code용 드롭인 |

<a name="wire"></a>
## 🔌 7. 내 제품 연결하기

제품은 함수 하나입니다. 헤더를 넣고, 곡면을 서술하고, 빌드합니다.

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

뷰는 코드가 아니라 데이터입니다:

```json
{
  "hero": {"size": [1200, 1200], "distance": 4.3, "yaw": 0.38, "pitch": 0.10, "samples": 2},
  "verdigris": {"size": [720, 720], "distance": 4.4, "yaw": 0.30,
                "colors": {"body": "#3E7F6E", "lid": "#3E7F6E"}}
}
```

페이지는 당신 것입니다. 뷰어는 그리기만 합니다.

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
## 🧪 8. 내보내기 전에 검사하기

| 명령 | 거부하는 것 |
| --- | --- |
| `vitrine build` | 없는 소스, 잘못된 패치, 깨진 법선, 빈 메시 |
| `vitrine audit` | 오래되었거나 사라진 렌더, 빈 이미지, 빌드가 만든 적 없는 이미지, 삽입된 이미지, 예산을 넘은 파일 |
| `vitrine verify` | 첫 뷰포트에 없는 캔버스, C++ 씬과 어긋나는 드로우 콜, 물체를 움직이지 않는 드래그, 깨진 마감 전환, 빠진 대체 화면 |

`journey.json`은 방문자가 걷는 길을 적고, 검사기는 그 길을 따라가며 지나는 모든 이미지가 빌드에서 나왔음을 증명합니다.

```json
[
  {"stage": "catalog", "items": ["brass", "verdigris", "noir"]},
  {"stage": "detail", "click": "#variant-verdigris", "items": ["verdigris"]},
  {"stage": "cart", "click": "#add", "items": ["verdigris"]}
]
```

> **검사가 실패하면 빌드는 끝난 것이 아닙니다.** 검사가 아니라 소스를 고치세요. 초록색을 얻으려고 검사를 지우는 것은 이 스킬이 완전히 금지하는 유일한 일입니다.

<a name="notes"></a>
## ⚠️ 9. 시작하기 전에

- 토큰 사용량은 현실입니다. 완성된 스토어프런트 하나는 에이전트와의 긴 대화입니다.
- 실행하기 전에 에이전트가 쓴 것을 읽어 보세요. `build.py`는 당신의 기계에서 C++를 컴파일하고 실행합니다.
- 예제 가게는 시연입니다. 가격, 장바구니, 결제는 설명용입니다.
- 실시간 보기에는 WebGL 2가 필요합니다. 없으면 페이지는 렌더된 PNG로 넘어갑니다. 그래서 렌더는 결코 선택 사항이 아닙니다.
- 소프트웨어 렌더링(헤드리스 브라우저, 가상 머신)은 측정상 일부러 느립니다. 프레임 시간 보고는 그 기계가 무엇을 했는지를 말하고, 당신의 노트북 속도를 말하지 않습니다.

<a name="languages"></a>
## 🌍 10. 어떤 언어로도 동작합니다

스킬에는 어떤 언어로든, 방언과 섞인 기술 은어까지 포함해 요청할 수 있습니다. 에이전트는 당신의 언어로 답하고, 모든 파일과 식별자, 주석, 문서는 영어로 쓰며, 현지 표현을 직역이 아니라 올바른 제품 결정으로 옮깁니다. 이 README는 열세 개 언어로 나옵니다. 둘이 어긋나면 영어판이 기준입니다.

<a name="files"></a>
## 📁 11. 저장소 구성

```
VITRINE/
├── VITRINE-SKILL.zip            the package, ready to attach to an agent
├── vitrine/                     the same files, readable
│   ├── SKILL.md               the skill: triggers, rules, workflow, gates
│   ├── README.md              engine guide
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── agents/openai.yaml
│   ├── vitrine.py · build.py · audit.py · verify.py · native.py
│   ├── engine/                vitrine.hpp · render.cpp · viewer.js
│   ├── references/            studio-finish.md
│   ├── .agents/skills/        drop-in for Codex
│   └── .claude/skills/        drop-in for Claude Code
├── examples/                  worked sites and products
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
├── assets/                    banner, pipeline diagrams, build screenshots
└── LICENSE
```

<a name="rights"></a>
## 🧾 12. 크레딧과 권리

- 이 프로젝트는 **Python Arabic**의 **Saql** 스킬을 포크한 것입니다 — [github.com/Pythonation/saql-3d-stores](https://github.com/Pythonation/saql-3d-stores) — 그리고 MIT 라이선스를 [`LICENSE`](LICENSE)에서 그대로 유지합니다.
- 원저자가 [3d.pythonation.com](https://3d.pythonation.com)에 공개한 다섯 개의 데모 스토어는 그의 작업입니다. 그 이미지와 링크는 그의 것으로 남고 여기서 수정하지 않습니다.
- [`assets/`](assets/)의 도표와 마크는 이 저장소가 생성한 순수 SVG입니다. 배너와 제품 스크린샷은 [`examples/`](examples/)의 제품을 `vitrine/engine/render.cpp`로 렌더링한 것입니다.
- **MIT 라이선스**로 배포됩니다. [`LICENSE`](LICENSE)를 보세요.

---

**모든 규칙 위에 하나:** 그 이미지를 소스에서 다른 각도로 다시 렌더링할 수 없다면, 그 가게에 둘 자격이 없습니다.

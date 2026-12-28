<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: 코드만으로 만든 인터랙티브 3D 스토어" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md"><b>한국어</b></a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# Vitrine: 코드로 만드는 인터랙티브 3D 스토어

Vitrine은 코딩 에이전트를 위한 스킬입니다. 붙이고 스토어를 한 줄로 설명하면, 제품을 C++ 지오메트리로 쓰고 자체 엔진으로 이미지를 렌더링하며, 제품이 WebGL 2에서 돌아가고 열리고 색이 바뀌는 페이지를 건넵니다.

## 목차

1. [Vitrine이란](#what)
2. [라이브 데모](#demos)
3. [설치](#install)
4. [사용법](#use)
5. [무엇을 만드는가](#builds)
6. [빌드 과정](#how)
7. [프로젝트 구조](#layout)
8. [결과 확인](#check)
9. [언어](#languages)
10. [라이선스](#license)

<a name="what"></a>
## 1. 1. Vitrine이란

- **이미지가 아니라 지오메트리.** 제품은 C++ 함수입니다. 점, 삼각형, 재질, 조명. 빌드가 그것을 컴파일하고 이미지를 직접 렌더링합니다.
- **명령 하나.** `python build.py`가 장면을 컴파일하고, 페이지에 필요한 모든 이미지를 렌더링하고, 브라우저에서 도는 JavaScript를 씁니다.
- **기본이 인터랙티브.** 같은 지오메트리가 WebGL 2에서 실시간으로 그려집니다. 끌어서 돌리고, 눌러서 열고, 색이나 맛을 바꿉니다.
- **결정적.** 같은 소스는 어느 기기에서든 매번 같은 빌드 해시와 같은 이미지를 냅니다.
- **외부 서비스 없음.** 계정도, API 키도, 인터넷에서 받아오는 폰트나 라이브러리도 없습니다.

<a name="demos"></a>
## 2. 2. 라이브 데모

이 스킬로 만든 세 스토어가 이 저장소에서 GitHub Pages로 돌아갑니다.

| 데모 | 할 수 있는 것 | 링크 |
| --- | --- | --- |
| 젤라토 | 세 스쿱이 눈앞에서 만들어집니다. 끌어서 컵을 돌리고, 맛을 바꾸고, 스쿱을 더합니다 | [ahmedsalama101.github.io/vitrine/gelato](https://ahmedsalama101.github.io/vitrine/gelato/) |
| 포트폴리오 | 각 프로젝트가 돌리고 열 수 있는 물체인 스튜디오 인덱스 | [ahmedsalama101.github.io/vitrine/portfolio](https://ahmedsalama101.github.io/vitrine/portfolio/) |
| 건설 | 마감 전의 골조. 짓기를 누르면 층이 하나씩 올라갑니다 | [ahmedsalama101.github.io/vitrine/construction](https://ahmedsalama101.github.io/vitrine/construction/) |

셋 다 한 페이지에: [ahmedsalama101.github.io/vitrine](https://ahmedsalama101.github.io/vitrine/)

<a name="install"></a>
## 3. 3. 설치

Python 3.10 이상, C++ 컴파일러(`g++`, `clang++`, MSVC 중 하나), WebGL 2를 지원하는 브라우저가 필요합니다. 그 외에는 없습니다.

```bash
git clone https://github.com/ahmedSalama101/vitrine.git
cd vitrine
```

또는 이 저장소에서 `VITRINE-CPP-ONLY-NO-IMAGEGEN.zip`을 받아 풀면 됩니다. 스킬 폴더가 그대로 들어 있습니다.

<a name="use"></a>
## 4. 4. 사용법

`skill/` 폴더나 zip을 코딩 에이전트에 붙이고 스토어를 한 줄로 설명하세요.

**Codex** — 새 프로젝트에서 폴더를 붙이고 이렇게 씁니다:

```
متجر أباجورة
```

**Claude Code** — `skill/`을 프로젝트에 넣고 같은 줄을 씁니다.

**OpenCode** — 같은 스킬, 같은 한 줄, 무료 모델.

에이전트가 스킬을 읽고 `product.cpp`를 쓰고 빌드를 돌려 열 수 있는 페이지를 줍니다.

<a name="builds"></a>
## 5. 5. 무엇을 만드는가

| 파일 | 설명 |
| --- | --- |
| `product.cpp` | 제품을 지오메트리로: 부품, 재질, 조명으로 장면을 채우는 하나의 함수 |
| `views.json` | 페이지가 필요로 하는 각 이미지의 카메라 |
| `build.py` | 빌드: C++를 컴파일하고 이미지를 렌더링하고 브라우저용 장면을 씁니다 |
| `engine/` | C++ 렌더러와 JavaScript 뷰어 |
| `generated/` | 빌드가 쓰는 이미지, 장면, 빌드 리포트 |

<a name="how"></a>
## 6. 6. 빌드 과정

<p align="center"><img src="images/how_it_works.jpg" alt="Vitrine 페이지가 만들어지는 과정" width="100%"></p>

1. **프롬프트.** 스토어를 한 줄로 쓰면 스킬이 폴더를 읽고 레이아웃을 고릅니다.
2. **`product.cpp`.** 제품은 지오메트리로 쓰입니다. 램프, 컵, 프레임을 점과 삼각형으로.
3. **`python build.py`.** 빌드가 C++를 컴파일하고 페이지의 모든 이미지를 렌더링하고 장면 파일을 씁니다.
4. **`viewer.js`.** 브라우저가 같은 지오메트리를 WebGL 2로 그립니다. 끌어서 돌리고, 눌러서 열고, 색을 고릅니다.

<a name="layout"></a>
## 7. 7. 프로젝트 구조

```
vitrine/
├─ skill/            에이전트에 붙이는 스킬
│  ├─ SKILL.md       에이전트가 따르는 절차
│  ├─ build.py       빌드
│  ├─ engine/        렌더러와 뷰어
│  ├─ references/    아트 디렉션과 채점 노트
│  └─ agents/        Codex, Claude Code, OpenCode 어댑터
├─ example/          가장 작은 프로젝트: 램프 하나, 이미지 세 장
├─ images/           이 README가 쓰는 이미지
└─ VITRINE-CPP-ONLY-NO-IMAGEGEN.zip   스킬, 바로 붙일 수 있음
```

<a name="check"></a>
## 8. 8. 결과 확인

```bash
cd example
python ../skill/build.py     # 장면과 이미지를 빌드합니다
python ../skill/audit.py     # 페이지가 요청하는 각 이미지가 있는지, 빌드와 맞는지 확인합니다
python ../skill/verify.py    # 브라우저에서 페이지를 열어 장면이 그려지는지 확인합니다
```

`build.py`는 빌드 리포트를 출력합니다. 해시, 부품, 정점과 삼각형 수, 쓴 각 이미지의 크기와 해시.

<a name="languages"></a>
## 9. 9. 언어

이 README는 14개 언어로 있습니다: العربية, English, 简体中文, Español, Français, Deutsch, Português, Italiano, Русский, Türkçe, 日本語, 한국어, हिन्दी, Bahasa Indonesia. 각 파일 위의 막대로 바꿀 수 있고, 모든 판이 같은 절을 다룹니다.

스킬 자체는 당신이 쓴 언어로 답합니다. 명령, 파일 이름, 코드는 그대로입니다.

<a name="license"></a>
## 10. 10. 라이선스

MIT. [LICENSE](LICENSE)를 보세요.

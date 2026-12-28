<p align="center">
  <img src="images/banner.jpg" alt="Vitrine: 코드만으로 만든 인터랙티브 3D 스토어" width="100%">
</p>

<p align="center"><sub>
<a href="README.md">العربية</a> · <a href="README.en.md">English</a> · <a href="README.zh.md">简体中文</a> · <a href="README.es.md">Español</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.pt.md">Português</a> · <a href="README.it.md">Italiano</a> · <a href="README.ru.md">Русский</a> · <a href="README.tr.md">Türkçe</a> · <a href="README.ja.md">日本語</a> · <a href="README.ko.md"><b>한국어</b></a> · <a href="README.hi.md">हिन्दी</a> · <a href="README.id.md">Bahasa Indonesia</a>
</sub></p>

# 🧊 Saql: 코드만으로 만드는 인터랙티브 3D 스토어

**📺 YouTube 에피소드: [Python Arabic 채널에서 보기](https://youtu.be/JKZITJka0wk)**

제품이 눈앞에서 열리고, 마우스로 돌아가고, 클릭 한 번에 색이 바뀌는 스토어를 본 적 있나요? 그 페이지에는 이미지나 영상 생성기로 그린 것이 하나도 없습니다. 모든 모델은 <bdi>C++</bdi>로 작성되었고, 브라우저가 WebGL 2로 실시간 보여 줍니다.

이 저장소는 에피소드에서 약속한 것입니다:

- 에피소드에서 Codex에 첨부한 그대로의 「Saql」 스킬 패키지: [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip).
- 같은 파일을 [`skill/`](skill/) 폴더에 열어 두었습니다. 쓰기 전에 읽어 보세요.
- 내 컴퓨터에서 바로 시험할 수 있는 작은 예제: 세 개의 곡면으로 만든 램프가 [`example/`](example/) 폴더에 있습니다.
- 에피소드의 다섯 스토어 링크. 직접 시험해 보세요.

## 📑 목차

1. [스토어를 직접 시험해 보기](#stores)
2. [「Saql」이란](#what)
3. [에피소드처럼 Codex에서 시작하기](#codex)
4. [Hostinger Connector로 Hostinger에 배포하기](#hostinger)
5. [같은 스킬을 무료 에이전트로: OpenCode](#opencode)
6. [작은 예제를 내 컴퓨터에서 시험하기](#example)
7. [시작하기 전에](#notes)
8. [저장소 구성](#files)
9. [권리](#rights)
10. [이 작업 후원하기](#support)

<a name="stores"></a>
## 🛍️ 1. 스토어를 직접 시험해 보기

<p align="center"><img src="images/stores.jpg" alt="다섯 개의 스토어" width="100%"></p>

| 스토어 | 무엇을 해 보나 | 링크 |
| --- | --- | --- |
| Luqayma | 과자가 열리고 속이 늘어납니다. 끌어서 돌리고 맛을 바꿔 보세요 | [3d.pythonation.com/luqayma](https://3d.pythonation.com/luqayma/) |
| Wathb | 신발이 부품으로 분해되고, 한쪽 신발만 커스터마이즈합니다 | [3d.pythonation.com/wathb](https://3d.pythonation.com/wathb/) |
| Sada | 스피커 색을 바꾸고 반사와 그림자를 살펴봅니다 | [3d.pythonation.com/sada](https://3d.pythonation.com/sada/) |
| Mawj One | 코드로 생성한 소리 경험: 차음을 켜고 끕니다 | [3d.pythonation.com/mawj-one](https://3d.pythonation.com/mawj-one/) |
| Rajja | 맛을 고르고 병을 흔들어 두 층을 섞은 뒤, 클릭하면 다시 나뉩니다 | [3d.pythonation.com/rajja](https://3d.pythonation.com/rajja/) |

모든 스토어를 한 페이지에: [3d.pythonation.com](https://3d.pythonation.com)

그리고 에피소드에서 Codex가 눈앞에서 만들고 Hostinger로 배포한 스토어: [abajoura.pythonation.com](https://abajoura.pythonation.com)

> 이 스토어들은 데모입니다. 가격과 장바구니는 보여 주기 위한 것이고 실제 결제는 없습니다. 「Mawj One」의 소리는 시뮬레이션이며 스피커 차음의 실제 시험은 아닙니다.

<a name="what"></a>
## 🧠 2. 「Saql」이란

스킬은 코딩 에이전트(Codex, Claude Code, OpenCode)가 시작 전에 읽는 지시와 작은 엔진입니다. 첫 규칙은 간단합니다: **어떤 단계에서도 이미지 생성기를 쓰지 않습니다.** 페이지의 모든 그림과 모든 모델은 <bdi>C++</bdi> 코드에서 나옵니다.

<p align="center"><img src="images/how_it_works.jpg" alt="페이지가 만들어지는 과정" width="100%"></p>

1. 에이전트가 `product.cpp`를 쓰고 제품을 수학적 곡면으로 설명합니다. 각 부분의 모양, 재질과 색, 그리고 움직이는 축입니다.
2. `python build.py`를 실행합니다. 코드를 컴파일해 돌리고, 메시를 검증하고, `engine/render.cpp`의 <bdi>C++</bdi> 렌더러로 정지 이미지를 그립니다.
3. 결과는 모델 파일 `generated/scene.js`와 페이지·색상용 PNG 이미지입니다.
4. `engine/viewer.js`가 같은 모델을 브라우저에서 WebGL 2로 실시간 보여 줍니다. 돌리기, 열기, 색 바꾸기.
5. `audit.py`는 사이트의 모든 이미지가 빌드에서 나왔음을 증명하고, `verify.py`는 데스크톱과 모바일 너비로 페이지를 열어 장바구니까지의 흐름을 걸어 봅니다.

<a name="codex"></a>
## 🚀 3. 에피소드처럼 Codex에서 시작하기

<p align="center"><img src="images/codex.jpg" alt="Codex에 스킬을 첨부하고 램프 스토어를 요청하기" width="70%"></p>

1. 이 저장소에서 [`SAQL-CPP-ONLY-NO-IMAGEGEN.zip`](SAQL-CPP-ONLY-NO-IMAGEGEN.zip)을 내려받습니다.
2. [Codex](https://openai.com/codex/)에서 비어 있는 새 프로젝트를 엽니다.
3. 파일을 첨부하고 요청을 적습니다. 두 단어여도 됩니다: 「램프 스토어」.
4. 빌드가 끝날 때까지 기다린 뒤 로컬 미리보기를 열어 스토어를 만져 봅니다.

두 번째 방법도 있습니다: [`skill/`](skill/) 폴더의 내용을 프로젝트 루트로 복사하세요. Codex용 `AGENTS.md`, Claude Code용 `CLAUDE.md`, `GEMINI.md`가 있고 모두 `SKILL.md`를 가리킵니다. `.agents/skills/saql`과 `.claude/skills/saql`에 스킬 사본도 들어 있습니다.

**내 컴퓨터에 필요한 것:** Python 3와 <bdi>C++17</bdi> 컴파일러(g++, clang++ 또는 MSVC). 특정 컴파일러를 지정하려면 `CXX` 변수를 설정하세요. 외부 라이브러리도, 내려받을 것도 없습니다. `verify.py`의 자동 검사만 Playwright가 필요합니다.

**시간:** 에피소드에서 Codex는 첫 완성본이 나올 때까지 약 30분 일했습니다. 서두르지 마세요.

<a name="hostinger"></a>
## 🔌 4. Hostinger Connector로 Hostinger에 배포하기

**🎁 Hostinger 새해 캠페인: [hostg.xyz/SHKXT](https://www.hostg.xyz/SHKXT), 코드 `PYTHONARABIC10`을 쓰면 추가 할인이 있습니다.**

<p align="center"><img src="images/connector.jpg" alt="Hostinger 패널의 연결 명령" width="100%"></p>

1. hPanel에서 **Dev tools**, 그다음 **API**, 그다음 **Connect your tools**를 엽니다.
2. 에이전트를 고르고(에피소드에서는 Codex를 골랐습니다), **Manual setup**, 그리고 연결 명령을 복사합니다. 우리에게 보여 준 명령은 이것입니다:

```bash
codex mcp add hostinger -- npx -y @hostinger/mcp
```

3. 명령을 실행하고(에피소드에서는 Codex 대화에 그대로 붙여 넣었습니다), 브라우저의 Hostinger 페이지에서 로그인을 승인합니다. API 키를 복사할 필요는 없습니다.
4. 연결이 되는지 확인합니다: Codex에 「내 계정의 도메인을 보여 줘」라고 합니다.
5. 배포를 요청합니다: 「램프 스토어를 내 도메인의 서브도메인에 배포해 줘」.
6. 나중에 바꿀 때: Codex에 변경을 요청하고 검토한 뒤 「업데이트를 사이트로 보내 줘」라고 합니다.

<p align="center"><img src="images/before_after.jpg" alt="업데이트 전과 후" width="100%"></p>

<a name="opencode"></a>
## 🆓 5. 같은 스킬을 무료 에이전트로: OpenCode

<p align="center"><img src="images/opencode.jpg" alt="OpenCode가 만든 Dar Al-Bariwat" width="100%"></p>

에피소드 끝에서 같은 패키지를 무료 모델(OpenCode Free 목록의 DeepSeek V4.1 Flash)과 함께 [OpenCode](https://opencode.ai)에 주었더니, 완전히 새로운 스토어 「Dar Al-Bariwat」을 만들었습니다. 방법은 같습니다: 파일을 첨부하고 요청을 적으면 됩니다.

> ⚠️ **주의:** 이 스킬은 토큰을 많이 쓸 수 있고, 무료 일일 할당량을 다 써 버릴 수 있습니다.

<a name="example"></a>
## 🧪 6. 작은 예제를 내 컴퓨터에서 시험하기

<p align="center"><img src="images/example_lamp.jpg" alt="램프 예제" width="100%"></p>

[`example/`](example/) 폴더에 세 개의 곡면(갓, 기둥, 받침)으로 만든 램프와 실시간 뷰어가 있는 페이지가 있습니다. 끌어서 돌리고, 갓 색을 고르고, 엽니다. 스킬 파일과 예제를 한 폴더에 모은 뒤 빌드하고 실행합니다:

```bash
mkdir lamp
cp -r skill/. lamp/
cp example/* lamp/
cd lamp
python build.py
python -m http.server 8000
```

그다음 브라우저에서 `http://localhost:8000`을 엽니다. 윈도우에서는 `skill` 내용과 `example` 파일을 원하는 방식으로 새 폴더에 복사하고 마지막 두 명령을 실행하세요.

이 예제를 리눅스에서 g++와 Python 3로 시험했습니다: 빌드는 `generated/hero.png`와 두 색상용 이미지 두 장을 만들고, 페이지는 WebGL 2로 동작합니다.

<a name="notes"></a>
## ⚠️ 7. 시작하기 전에

- 토큰 사용량이 큽니다. 특히 무료 모델에서 그렇습니다.
- 빌드가 오래 걸릴 수 있고, 에이전트가 쓴 것을 내 컴퓨터에서 실행하기 전에 검토하세요.
- 여기 스토어들은 데모입니다: 가격과 장바구니는 보여 주기 위한 것이고 실제 결제는 없습니다.
- 실시간 보기에는 WebGL 2를 지원하는 브라우저가 필요합니다. 없으면 렌더된 이미지가 그 자리에 남습니다.

<a name="files"></a>
## 📁 8. 저장소 구성

```
saql-3d-stores/
├── SAQL-CPP-ONLY-NO-IMAGEGEN.zip   에피소드에서 첨부한 그대로의 패키지
├── skill/                          같은 패키지, 읽을 수 있게 열어 둠
│   ├── SKILL.md                    스킬 지시
│   ├── README.md                   엔진과 검증 안내
│   ├── AGENTS.md · CLAUDE.md · GEMINI.md
│   ├── build.py · native.py        빌드와 렌더링
│   ├── audit.py · verify.py        자산과 페이지 검사
│   ├── engine/                     saql.hpp · render.cpp · viewer.js
│   ├── references/studio-polish.md
│   ├── agents/openai.yaml
│   ├── .agents/skills/saql/        Codex용 사본
│   └── .claude/skills/saql/        Claude Code용 사본
├── example/                        램프 예제
│   ├── product.cpp
│   ├── views.json
│   └── index.html
├── images/
└── LICENSE
```

<a name="rights"></a>
## 🙏 9. 권리

- 이 에피소드는 Hostinger의 후원입니다(유료 제휴).
- Codex는 OpenAI의 도구이고 OpenCode는 오픈 소스 프로젝트이며, 각자의 약관이 있습니다.
- 이 저장소의 파일은 MIT 라이선스입니다([`LICENSE`](LICENSE) 참고).

<a name="support"></a>
## 🤝 10. 이 작업 후원하기

- 도움이 되었다면 저장소에 ⭐를, 오류나 개선점이 있으면 Issue를 열어 주세요.
- [Patreon](https://www.patreon.com/pythonation) 또는 [PayPal](https://www.paypal.me/pythonation)에서 채널을 후원할 수 있습니다.
- 팔로우: [YouTube](https://www.youtube.com/@PythonArab) · [X](https://x.com/python_ar) · [Instagram](https://www.instagram.com/python.ar/) · [TikTok](https://www.tiktok.com/@pythonation) · [LinkedIn](https://www.linkedin.com/company/pythonation/) · [Facebook](https://facebook.com/pythonation)

가장 먼저 만들 스토어는 무엇인가요? 에피소드 댓글에 알려 주세요.

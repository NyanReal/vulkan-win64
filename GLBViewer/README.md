# GLB Viewer

Vulkan 기반 Windows 64비트 GLB (glTF Binary) 3D 모델 뷰어입니다.

![Vulkan](https://img.shields.io/badge/Vulkan-1.2-red?logo=vulkan)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![License](https://img.shields.io/badge/License-MIT-green)

## 기능

- **GLB 파일 로딩** — tinygltf를 사용한 glTF Binary 파싱
- **3D 렌더링** — Vulkan 그래픽스 파이프라인, Blinn-Phong 라이팅
- **궤도 카메라** — 마우스 드래그 회전, 우클릭 패닝, 스크롤 줌
- **Dear ImGui UI** — 파일 열기 다이얼로그, 모델 정보 표시
- **가변 창 크기** — 실시간 프레임버퍼 리사이즈

## 기술 스택

| 항목 | 라이브러리 |
|------|-----------|
| 그래픽스 API | Vulkan 1.2 |
| 윈도우/입력 | GLFW 3.4 |
| 수학 | GLM 1.0.1 |
| GLB 파싱 | tinygltf 2.9.5 |
| GUI | Dear ImGui 1.91.8 |
| 이미지 로딩 | stb_image |

## 사전 요구사항

1. **Visual Studio 2022** (C++ 데스크톱 개발 워크로드)
2. **[Vulkan SDK](https://vulkan.lunarg.com/sdk/home)** (LunarG)
3. **CMake 3.24+**
4. **Git**

## 빌드 방법

```bash
# 1. 프로젝트 클론
git clone https://github.com/your-repo/vulkan-win64.git
cd vulkan-win64/GLBViewer

# 2. 빌드 디렉토리 생성 및 CMake 설정
cmake -B build -S .

# 3. 빌드
cmake --build build --config Release

# 4. 실행
./build/Release/GLBViewer.exe
```

> **참고**: 모든 의존성(GLFW, GLM, Dear ImGui, tinygltf, stb)은 CMake FetchContent를 통해 자동으로 다운로드됩니다.

## 조작법

| 입력 | 동작 |
|------|------|
| 좌클릭 드래그 | 카메라 회전 |
| 우클릭 드래그 | 카메라 패닝 |
| 스크롤 | 줌 인/아웃 |

## 프로젝트 구조

```
GLBViewer/
├── CMakeLists.txt          # 빌드 설정 (FetchContent)
├── src/
│   ├── main.cpp            # 진입점, 이벤트 루프
│   ├── vulkan_context.*    # Vulkan 초기화
│   ├── renderer.*          # 그래픽스 파이프라인
│   ├── mesh.*              # GLB 메시 로딩
│   ├── camera.*            # 궤도 카메라
│   └── gui.*               # Dear ImGui 통합
├── shaders/
│   ├── shader.vert         # 버텍스 셰이더
│   └── shader.frag         # 프래그먼트 셰이더
└── assets/                 # GLB 파일 (사용자 제공)
```

## 라이선스

MIT License — [LICENSE](LICENSE) 파일 참조

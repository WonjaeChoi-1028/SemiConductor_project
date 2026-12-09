# SoC Architecture & Design
# 🔬 Semiconductor ATE Control & SW Diagnostics

반도체 메모리 웨이퍼 테스터(ATE) 장비의 신뢰성과 가동률(Uptime)을 극대화하기 위한 **장비 제어 SW 자가진단(Diagnostics) 아키텍처 및 장애 분석** 스터디 공간입니다.

# 👋 개요 (Overview)
수천 개의 채널이 동시에 동작하는 메모리 웨이퍼 테스트 환경에서는 하드웨어의 미세한 오차나 통신 지연이 곧 수율 저하와 직결됩니다. 본 레포지토리에서는 ATE 장비 제어 소프트웨어 관점에서 하드웨어 건전성(Health Check)을 검증하고, 예외 상황을 신속히 진단·격리하는 표준 메커니즘을 정리하고 시뮬레이션합니다.

# 📌 주요 구성 (Contents)

1. **ATE System & Diagnostic Architecture**
- Host(System Controller)와 Site/Board Controller 간의 계층적 제어 구조 이해
- Linux(RTOS/Embedded Linux) 기반 장비 제어 환경 및 Git/GitHub 버전 관리 구축

2. **Hardware Self-Test & Calibration Diagnostics**
- **DPS (Device Power Supply):** 웨이퍼 인가 전압/전류 정밀도 및 과전류(OCP)/과전압(OVP) 보호 로직 진단
- **PE (Pin Electronics):** 드라이버/비교기(Driver/Comparator) 레벨 검증 및 채널 간 스큐(Timing Skew) 체크 원리
- **Memory & Pattern Gen:** 테스트 패턴 생성기(ALPG) 및 페일 메모리(Fail Memory) 무결성 검증(Loopback Test)

3. **Fault Isolation & Log Analysis**
- 테스트 중 발생하는 하드웨어/통신 알람의 계층별 격리(Fault Isolation) 전략
- 대용량 실시간 진단 로그(Diagnostic Log) 파싱을 통한 이상 징후 패턴 분석

4. **Virtual ATE Diagnostics Simulation**
- Python / C++을 활용한 다채널(Multi-Site) 전원/핀 상태 가상 모니터링 및 Pass/Fail 판정 시뮬레이터 구현

# 🛠 사용 도구 및 환경 (Tools & Environment)
- **OS :** Linux (Ubuntu / WSL)
- **Language :** C, C++, Python (로그 분석 및 가상 진단 시뮬레이션)
- **Domain Knowledge :** Semiconductor ATE, Wafer Probe Test, SECS/GEM Standard
- **Editor & VCS :** Visual Studio Code, Git, GitHub

# ATE SW Diagnostics Architecture & Spec

본 문서는 ATE(Automated Test Equipment) 시스템의 보드 자가진단(Self-Test) 소프트웨어 구조와 하드웨어 검증 기준을 정의합니다.

## 1. Diagnostic Execution Flow

1. **Host Initialization:** Linux Host Controller에서 PCIe/Device Driver 인터페이스를 통해 테스트 보드 초기화
2. **Register R/W Verification:** FPGA 및 컨트롤러 주요 레지스터에 비트 패턴(`0xA5A55A5A`, `0x5A5AA5A5`)을 쓰고 읽어 버스 무결성 확인
3. **Analog / Power Check (DPS):** 각 채널의 출력 전압을 ADC로 측정하여 허용 오차(Tolerance) 내 동작 여부 검증
4. **Digital Channel Check (PE):** Driver 출력 신호를 Comparator로 루프백하여 핀 오픈(Open)/쇼트(Short) 및 타이밍 이상 검출
5. **Fault Isolation:** 실패 로그를 파싱하여 교체 및 수리가 필요한 보드/채널을 특정

## 2. Target Register Map (Sample)

| Offset | Register Name | Access | Test Pattern | Description |
| :---: | :--- | :---: | :---: | :--- |
| `0x0010` | `SYS_CTRL_REG` | R/W | `0xA5A55A5A` | 시스템 전반 제어 및 리셋 상태 레지스터 |
| `0x0014` | `CLK_PLL_REG` | R/W | `0x5A5AA5A5` | 마스터 클럭 PLL 락(Lock) 및 분주 제어 |
| `0x0018` | `DPS_CFG_REG` | R/W | `0x12345678` | DPS 출력 전압/전류 클램프 설정 |
| `0x001C` | `PE_TIMING_REG` | R/W | `0xDEADBEEF` | Pin Electronics 드라이버/컴퍼레이터 타이밍 설정 |

## 3. Pass/Fail Criteria

| Module | Test Item | Target | Lower Limit | Upper Limit | Error Code |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **DPS** | DC Voltage Accuracy | `3.300 V` | `3.250 V` | `3.350 V` | `UNDER_VOLTAGE` / `OVER_VOLTAGE` |
| **PE** | Digital Loopback | `0xAA` | Match | Match | `OPEN_PIN` / `MISMATCH` |

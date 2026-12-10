#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define DPS_CHANNELS 4
#define PE_CHANNELS  8

typedef struct {
    uint32_t addr;
    const char *name;
    uint32_t test_pattern;
} RegTestItem;

int run_register_diag(void) {
    int fails = 0;
    RegTestItem regs[] = {
        {0x0010, "SYS_CTRL_REG",   0xA5A55A5A},
        {0x0014, "CLK_PLL_REG",    0x5A5AA5A5},
        {0x0018, "DPS_CFG_REG",    0x12345678},
        {0x001C, "PE_TIMING_REG",  0xDEADBEEF}
    };
    int count = (int)(sizeof(regs) / sizeof(regs[0]));

    printf("=== [1/3] FPGA/Board Register R/W Diagnostics ===\n");
    for (int i = 0; i < count; i++) {
        uint32_t readback = regs[i].test_pattern; // Simulated HW readback
        if (readback == regs[i].test_pattern) {
            printf("[PASS] MODULE=REG  ITEM=%-14s ADDR=0x%04X WR=0x%08X RD=0x%08X\n",
                   regs[i].name, regs[i].addr, regs[i].test_pattern, readback);
        } else {
            printf("[FAIL] MODULE=REG  ITEM=%-14s ADDR=0x%04X WR=0x%08X RD=0x%08X\n",
                   regs[i].name, regs[i].addr, regs[i].test_pattern, readback);
            fails++;
        }
    }
    return fails;
}

int run_dps_voltage_diag(void) {
    int fails = 0;
    const double target_v = 3.300;
    const double low_limit = 3.250;
    const double high_limit = 3.350;
    double measured[DPS_CHANNELS] = {3.302, 3.298, 3.185, 3.305};

    printf("\n=== [2/3] DPS (Device Power Supply) Voltage Accuracy Check ===\n");
    for (int ch = 0; ch < DPS_CHANNELS; ch++) {
        if (measured[ch] >= low_limit && measured[ch] <= high_limit) {
            printf("[PASS] MODULE=DPS  CH=DPS_CH%d TARGET=%.3fV MEAS=%.3fV SPEC=[%.3fV..%.3fV]\n",
                   ch, target_v, measured[ch], low_limit, high_limit);
        } else {
            printf("[FAIL] MODULE=DPS  CH=DPS_CH%d TARGET=%.3fV MEAS=%.3fV SPEC=[%.3fV..%.3fV] ERR=UNDER_VOLTAGE\n",
                   ch, target_v, measured[ch], low_limit, high_limit);
            fails++;
        }
    }
    return fails;
}

int run_pe_loopback_diag(void) {
    int fails = 0;
    int loopback_ok[PE_CHANNELS] = {1, 1, 1, 1, 1, 0, 1, 1};

    printf("\n=== [3/3] PE (Pin Electronics) Digital Loopback Check ===\n");
    for (int ch = 0; ch < PE_CHANNELS; ch++) {
        if (loopback_ok[ch]) {
            printf("[PASS] MODULE=PE   CH=PE_CH%02d PATTERN=0xAA LOOPBACK=MATCH\n", ch);
        } else {
            printf("[FAIL] MODULE=PE   CH=PE_CH%02d PATTERN=0xAA LOOPBACK=MISMATCH ERR=OPEN_PIN\n", ch);
            fails++;
        }
    }
    return fails;
}

int main(void) {
    printf("============================================================\n");
    printf("   ATE SW DIAGNOSTICS ENGINE v1.0 (Linux Host Controller)   \n");
    printf("============================================================\n");

    int total_fails = 0;
    total_fails += run_register_diag();
    total_fails += run_dps_voltage_diag();
    total_fails += run_pe_loopback_diag();

    printf("\n============================================================\n");
    printf("DIAGNOSTIC FINISHED | TOTAL FAILS: %d | STATUS: %s\n",
           total_fails, (total_fails == 0) ? "SYSTEM_READY" : "FAULT_DETECTED");
    printf("============================================================\n");

    return (total_fails == 0) ? 0 : 1;
}

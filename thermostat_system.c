#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROUND 20

typedef struct {
    float target;
    float limit;
    float temp;
    int mode;
    int heatTimes;
    int coolTimes;
    int holdTimes;
    float sum;
} System;

float Measure(float base)
{
    return base + (rand() % 141 - 70) / 100.0f;
}

int Judge(float temp, float target, float limit)
{
    if (temp < target - limit) {
        return 1;
    }
    if (temp > target + limit) {
        return 2;
    }
    return 0;
}

void Report(System *sys, int round)
{
    printf("第 %2d 分钟  温度 %5.2f C  加热器 %s  风扇 %s  ",
           round, sys->temp,
           sys->mode == 1 ? "开" : "关",
           sys->mode == 2 ? "开" : "关");

    if (sys->mode == 1) {
        printf("状态: 升温\n");
    } else if (sys->mode == 2) {
        printf("状态: 降温\n");
    } else {
        printf("状态: 恒温\n");
    }
}

int main(void)
{
    System sys;
    int round;
    float temp;

    srand((unsigned)time(NULL));

    printf("========== 恒温控制系统 ==========\n");
    printf("请输入目标温度(10~40): ");
    scanf("%f", &sys.target);
    printf("请输入允许误差(0.5~5): ");
    scanf("%f", &sys.limit);

    if (sys.target < 10 || sys.target > 40 || sys.limit < 0.5f || sys.limit > 5.0f) {
        printf("输入参数超出范围, 程序结束\n");
        return 1;
    }

    temp = sys.target + 3.0f;
    sys.heatTimes = 0;
    sys.coolTimes = 0;
    sys.holdTimes = 0;
    sys.sum = 0;

    printf("\n目标温度: %.2f C   允许误差: %.2f C\n\n", sys.target, sys.limit);

    for (round = 1; round <= ROUND; round++) {
        sys.temp = Measure(temp);
        sys.mode = Judge(sys.temp, sys.target, sys.limit);

        if (sys.mode == 1) {
            sys.heatTimes++;
        } else if (sys.mode == 2) {
            sys.coolTimes++;
        } else {
            sys.holdTimes++;
        }

        sys.sum += sys.temp;
        Report(&sys, round);

        if (sys.mode == 1) {
            temp += 1.20f;
        } else if (sys.mode == 2) {
            temp -= 1.00f;
        } else {
            temp -= 0.70f;
        }

        if (round % 5 == 0) {
            temp += 2.00f;
            printf("              (第 %d 分钟 外界热源进入, 温度上升)\n", round);
        }
    }

    printf("\n加热 %d 次, 制冷 %d 次, 恒温 %d 次\n",
           sys.heatTimes, sys.coolTimes, sys.holdTimes);
    printf("平均温度: %.2f C\n", sys.sum / ROUND);
    printf("与目标偏差: %+.2f C\n", sys.sum / ROUND - sys.target);
    printf("系统运行结束\n");

    return 0;
}

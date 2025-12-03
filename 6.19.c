#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROLLS 36000
#define MIN_SUM 2
#define MAX_SUM 12
#define ARRAY_SIZE (MAX_SUM + 1)
#define TOLERANCE_PERCENT 5.0

int main(void) {
    int counts[ARRAY_SIZE] = {0};
    int die1, die2, sum;

    int theoretical_combinations[ARRAY_SIZE] =
    {
        0, 0, // 忽略索引 0 和 1
        1,  // 點數 2
        2,  // 點數 3
        3,  // 點數 4
        4,  // 點數 5
        5,  // 點數 6
        6,  // 點數 7
        5,  // 點數 8
        4,  // 點數 9
        3,  // 點數 10
        2,  // 點數 11
        1   // 點數 12
    };

    srand(time(NULL));

    for (int i = 0; i < ROLLS; i++) 
    {
        die1 = (rand() % 6) + 1;
        die2 = (rand() % 6) + 1;
        sum = die1 + die2;

        if (sum >= MIN_SUM && sum <= MAX_SUM) 
        {
            counts[sum]++;
        }
    }

    printf("雙骰子投擲模擬結果 (總共 %d 次)\n", ROLLS);
    printf("------------------------------------------------------------------------\n");
    printf("| 總點數 | 理論組合數 | 實際出現次數 | 理論機率 | 實際頻率 | 差異百分比 |\n");
    printf("------------------------------------------------------------------------\n");

    int all_results_reasonable = 1;

    for (int i = MIN_SUM; i <= MAX_SUM; i++) 
    {
        double theoretical_probability = (double)theoretical_combinations[i] / 36.0;
        double theoretical_expected_rolls = theoretical_probability * ROLLS;
        double actual_frequency = (double)counts[i] / ROLLS;
        double difference_percent = 0.0;
        if (theoretical_expected_rolls > 0) 
        {
            difference_percent = fabs(counts[i] - theoretical_expected_rolls) / theoretical_expected_rolls * 100.0;
        }

        printf("| %6d | %10d | %14d | %10.4f | %10.4f | %10.2f%% |\n",
               i,
               theoretical_combinations[i],
               counts[i],
               theoretical_probability,
               actual_frequency,
               difference_percent);
        
        if (difference_percent > TOLERANCE_PERCENT) 
        {
            all_results_reasonable = 0; 
        }
    }
    printf("------------------------------------------------------------------------\n\n");

    printf("🎯 結果合理性分析 (容許差異範圍: %.2f%%):\n", TOLERANCE_PERCENT);

    for (int i = MIN_SUM; i <= MAX_SUM; i++)
    {
        double theoretical_probability = (double)theoretical_combinations[i] / 36.0;
        double theoretical_expected_rolls = theoretical_probability * ROLLS;
        double difference_percent = 0.0;
        if (theoretical_expected_rolls > 0) 
        {
            difference_percent = fabs(counts[i] - theoretical_expected_rolls) / theoretical_expected_rolls * 100.0;
        }

        printf("* 點數 %2d (預期次數: %.2f): ", i, theoretical_expected_rolls);

        if (difference_percent <= TOLERANCE_PERCENT) 
        {
            printf("結果合理 (差異: %.2f%%)\n", difference_percent);
        } 
        else 
        {
            printf("結果**不合理** (差異: %.2f%%) <- 超出 %.2f%% 的容許範圍!\n", 
                   difference_percent, TOLERANCE_PERCENT);
        }
    }
    
    printf("\n**總結結論:** ");
    if (all_results_reasonable) 
    {
        printf("所有點數的實際出現次數都合理地接近其理論預期次數。\n");
    } 
    else 
    {
        printf("部分點數的實際出現次數與理論預期有較大差異。這在隨機模擬中偶爾會發生，您可以嘗試增加投擲次數來提高準確性。\n");
    }
    return 0;
}
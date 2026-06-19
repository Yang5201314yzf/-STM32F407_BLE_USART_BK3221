#include "GPIO.h"
#include "USART.h"
#include "USART2.h"
#include "stm32f4xx.h" // Device header
#include <stdlib.h>
#include <string.h>

/**
 * @brief 主函数入口，负责系统初始化和主循环逻辑处理
 *
 * @details
 * 1. **硬件初始化**：
 *    - 初始化LED、按键、蜂鸣器
 *    - 初始化USART1（调试/命令串口）和USART2（蓝牙模块串口），波特率均为115200
 *    - 执行一次短暂的蜂鸣器提示（100ms），表示系统启动
 *
 * 2. **主循环逻辑**（非阻塞双向转发）：
 *    - USART1 → USART2：串口助手数据转发给蓝牙模块
 *    - USART2 → USART1：蓝牙模块/手机数据转发给串口助手显示
 *    - **LED控制指令**：字符串包含 "LED:" 时解析后续数值，以LED二进制方式显示数值
 *    - **AT指令透传**：字符串包含 "AT" 时，将指令发送给USART2（蓝牙模块）
 *      - 清空USART2接收缓冲区
 *      - 发送指令后，采用"空闲超时机制"接收回复
 *        - 每次尝试从环形缓冲区读取数据片段
 *        - 有数据时，追加到总缓冲区并重置空闲计时器
 *        - 无数据时，延时20ms并累积空闲时间
 *        - 累积超过300ms空闲时间，认为接收完成
 *      - 打印接收到的完整AT回复
 *      - **选择性校验**：仅对非 "AT+" 开头的指令（如 "AT" 单独指令）进行 "OK" 关键字校验，并打印 "BT OK" 或 "BT FAIL"
 *
 * @param void 无参数
 * @return int 程序退出状态码（在嵌入式系统中通常不返回）
 */
int main(void)
{
    // 初始化步骤：LED、按键、蜂鸣器
    LED_Init();
    Key_Init();
    Buzzer_Init();

    // 初始化串口：USART1用于调试/命令，USART2用于连接蓝牙模块
    USART1_Init(115200);
    USART2_Init(115200);

    // 上电蜂鸣器提示
    BEEP_ON;
    Delay_Nop_Ms(100);
    BEEP_OFF;

    while (1)
    {
        // ============================================================
        // Direction 1: USART1 -> USART2 (serial assistant -> BK3231)
        // Non-blocking: reads whatever has arrived in the ring buffer
        // ============================================================
        char str1[100] = {0};
        u16 n1 = USART1_RxBuffer_ReadString(str1, sizeof(str1));

        if (n1 > 0)
        {
            printf("USART1-> %s\r\n", str1);

            // LED control command: format "LED:<value>"
            if (strstr(str1, "LED:"))
            {
                int data = 0;
                sscanf(strstr(str1, "LED:"), "LED:%d", &data);
                printf("data = %d\r\n", data);
                LED_Binary(data);
            }

            // AT command: forward to BK3231 and wait for response
            if (strstr(str1, "AT"))
            {
                // Flush BK3231 RX buffer to discard stale data
                USART2_RxBuffer_Flush();
                USART2_SendString(str1);

                /*
                 * Receive BK3231 response with idle timeout (300ms).
                 * ISR writes bytes into ring buffer; here we pull them out.
                 */
                char AT[512] = {0};
                u16 total = 0;
                u32 idle_ms = 0;
                const u32 poll_ms = 20;

                while (idle_ms < 300)
                {
                    char chunk[128];
                    u16 n = USART2_RxBuffer_ReadString(chunk, sizeof(chunk));

                    if (n > 0)
                    {
                        u16 space = sizeof(AT) - total - 1;
                        u16 copy = (n < space) ? n : space;
                        memcpy(AT + total, chunk, copy);
                        total += copy;
                        AT[total] = '\0';
                        idle_ms = 0;
                    }
                    else
                    {
                        Delay_Nop_Ms(poll_ms);
                        idle_ms += poll_ms;
                    }
                }

                printf("AT = %s\r\n", AT);

                // Only check OK for non-AT+ commands
                if (strstr(str1, "AT+") == NULL)
                {
                    if (total > 0 && strstr(AT, "OK"))
                        printf("BT OK\r\n");
                    else
                        printf("BT FAIL\r\n");
                }
            }
            else
            {
                // Non-AT data: forward directly to USART2 (BK3231)
                USART2_SendString(str1);
            }
        }

        // ============================================================
        // Direction 2: USART2 -> USART1 (BK3231/phone -> serial assistant)
        // Forwards any data arriving from the phone via Bluetooth
        // ============================================================
        char str2[256] = {0};
        u16 n2 = USART2_RxBuffer_ReadString(str2, sizeof(str2));

        if (n2 > 0)
        {
            printf("USART2-> %s\r\n", str2);
        }

        // Small idle delay to avoid busy-looping
        Delay_Nop_Ms(5);
    }
}

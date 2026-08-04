# M433-I2C-LM75-Template

Nuvoton M433 系列 MCU（`M433SE8AE`）專案範本，衍生自官方 `SampleCode/Template`，加入 **I2C0 讀取 LM75 溫度感測器** 範例。

## 功能

- HXT 12MHz 經 PLL 產生 144MHz HCLK；UART0 115200-8N1 輸出除錯訊息。
- I2C0 100kHz，讀取 LM75（位址 `0x48`）：開機 dump 全部暫存器，之後每秒印出溫度與 `Hello World`。

## 接線

| 訊號 | Pin |
|------|-----|
| UART0 TXD / RXD | PB.13 / PB.12 |
| I2C0 SDA / SCL | PA.4 / PA.5（需上拉電阻） |

## 建置

- **Keil**：開啟 `Keil/Template.uvprojx`，Build 後以 Nu-Link 燒錄。
- **IAR**：開啟 `IAR/Template.eww`。
- **GCC**：以 Eclipse CDT 匯入 `GCC` 資料夾，需 GNU Arm Embedded Toolchain。

燒錄後以終端機（115200-8N1）連接 UART0 觀察輸出。BSP 驅動程式位於上層 `Library/StdDriver`、`Library/Device`。

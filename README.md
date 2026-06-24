# 基於 RISC-V SoC 之互動式按鍵反應檢測系統

本專題設計並實作一個以 **PicoRV32 RISC-V 軟核心** 為決策中樞的互動式按鍵反應檢測系統，於 **Digilent Basys 3** 開發板上驗證 CPU、記憶體與 I/O 周邊之間的互動關係。系統由 CPU 透過自行設計的 Memory-mapped I/O 介面讀取按鍵輸入，並將運算結果寫入七段顯示器與 LED 暫存器。

---

## 1. 專題名稱
**基於 RISC-V SoC 之互動式按鍵反應檢測系統**
（EEB318A 數位系統設計與實驗 - 期末專題成果）

* **展示影片**：](https://youtube.com/shorts/gieglu0DniM)

---

## 2. 使用開發板
* **Digilent Basys 3 (Artix-7 FPGA)**
  * 核心晶片：XC7A35T-1CPG236C

---

## 3. 使用工具版本
* **硬體開發與燒錄**：Xilinx Vivado 202x.x (建議支援 Artix-7 系列之版本)
* **韌體編譯工具鏈**：RISC-V GCC Toolchain (`riscv32-unknown-elf-` 或 `riscv-none-embed-`)
* **開發環境環境**：Windows 11 + WSL (Ubuntu) 作為韌體編譯環境

---

## 4. 專案資料夾結構
```text
.
├── src/
│   ├── rtl/
│   │   ├── soc_top.v       # 自行設計的頂層模組與 Memory-mapped I/O 位址解碼器
│   │   └── picorv32.v      # 開源 PicoRV32 RISC-V CPU 核心
│   └── firmware/
│       ├── firmware.c      # C 語言韌體程式（隨機延遲、計分與顯示邏輯）
│       ├── start.S         # 啟動程式（初始化堆疊並呼叫 main）
│       └── link.ld         # Linker Script（定義指令與資料記憶體邊界）
├── constraints/
│   └── constraints.xdc     # Basys 3 腳位約束檔（按鍵、LED、七段顯示器）
├── build/
│   └── firmware.hex        # 編譯產生供 Verilog $readmemh 讀取的機器碼
└── README.md               # 本說明文件

```

---

## 5. 如何載入或修改 RISC-V 程式

本系統的程式逻辑（如計時、隨機數、輸出計算）均以 C 語言撰寫，必須編譯為機器碼 hex 檔案供硬體載入。

1. **進入韌體目錄**：

```bash
   cd src/firmware/

```

2. **修改程式**：
可直接編輯 `firmware.c` 調整隨機延遲演算法、按鍵偵測機制或七段顯示器的顯示流程。
3. **編譯韌體**：
使用 RISC-V 工具鏈進行編譯並轉換為 Verilog 讀取的 Hex 格式：

```bash
   # 編譯、連結並產生 firmware.hex
   riscv32-unknown-elf-gcc -O2 -mabi=ilp32 -march=rv32i -Wl,-Bstatic,-T,link.ld,-Map,firmware.map -ffreestanding -nostdlib -o firmware.elf start.S firmware.c
   riscv32-unknown-elf-objcopy -O verilog firmware.elf ../../build/firmware.hex

```

*註：編譯完成後，`soc_top.v` 會透過 `$readmemh("firmware.hex", ...)` 自動將新程式載入指令記憶體中。*

---

## 6. 如何產生 Bitstream

1. 開啟 **Vivado** 並建立新專案，晶片選擇 `xc7a35tcpg236-1` (Basys 3)。
2. 將 `src/rtl/` 目錄下的 `soc_top.v` 與 `picorv32.v` 加入專案作為 **Design Sources**。
3. 將 `constraints/constraints.xdc` 加入專案作為 **Constraints**。
4. 確保將編譯好的 `firmware.hex` 放至 Vivado 專案可讀取到的路徑，或加入為模擬/初始化檔案。
5. 點擊左側 Flow Navigator 中的 **Run Synthesis** $\rightarrow$ **Run Implementation**。
6. 點擊 **Generate Bitstream**，等待生成 `.bit` 檔案。

---

## 7. 如何燒錄到 FPGA 開發板

1. 使用 Micro-USB 線連接 Basys 3 開發板至電腦，並開啟開發板電源開關。
2. 在 Vivado 中點擊 **Open Hardware Manager**，並點選 **Auto Connect** 偵測板端。
3. 右鍵點選目標晶片，選擇 **Program Device**。
4. 選擇剛才產生的 `.bit` Bitstream 檔案，點擊 **Program** 進行燒錄。

---

## 8. 如何操作與測試

1. **系統啟動**：燒錄完成後，SoC 系統會自動重設並開始執行指令記憶體中的 `firmware.hex`。
2. **觀察運作**：

* 在目前版本中，CPU 執行韌體會驅動七段顯示器呈現 `0–9` 的規律性數值變化，這證明了 CPU 經由位址解碼至顯示周邊的資料路徑（Memory-mapped I/O）完全正確。

3. **輸入測試**：按下板上指定的 Button 鍵，CPU 將透過 `0x10000004` 位址讀取狀態暫存器，並即時改變七段顯示器的輸出數值。

---

## 9. 已知問題與後續改善

* **計分定格顯示限制**：原本規劃在五輪測試結束後定格顯示累計總分，目前因韌體計分流程中顯示更新時序的安排問題，呈現為持續更新狀態。未來將調整 `show_score()` 的呼叫時機以利定格。
* **按鍵與顯示器交互影響**：操作七段顯示器旁的按鍵時，部分顯示線段會受到輕微干擾。初步研判為 XDC 約束檔中腳位重疊或干擾，後續將對照原廠 Master XDC 手冊重新核對。
* **LED 實體訊號未觀測**：LED 控制邏輯已在硬體中完整實作並通過 Synthesis/Implementation 檢查，但受現場儀器限制，尚未以視覺或邏輯分析儀確認實體訊號。後續規劃加入 Vivado ILA (Integrated Logic Analyzer) 擷取 FPGA 內部波形。

---

## 10. 外部來源與授權說明

* **PicoRV32 RISC-V CPU Core**：
* **來源**：[github.com/cliffordwolf/picorv32](https://www.google.com/search?q=https://github.com/cliffordwolf/picorv32)
* **授權**：ISC License
* **修改說明**：本專案未修改其核心原始碼，直接作為 SoC 決策中樞整合，並自行設計外部位址解碼邏輯與其互動。
* **自行撰寫部分**：`soc_top.v` 頂層電路、`firmware.c` 韌體程式、`start.S` 啟動組合語言、`link.ld` 鏈結指令檔及 `constraints.xdc` 腳位約束檔，皆為專題作者自行實作與驗證。

```

```# reaction-game-riscv

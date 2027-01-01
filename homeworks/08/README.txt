Homework #8
414410068 丁家駿

一、程式內容

  README.txt: 這個檔案 
  hw8_t.c: Non-SIMD version
  hw8simd_t.c: SIMD version 
  Makefile: make script
  data.txt: 測資，包含兩個100x1000的浮點數陣列
  sample.txt: 測資，包含homework文件給出的兩個4x4的整數陣列，驗證hw8_t.c用
  sample2.txt: 測資，包含兩個4x8的整數陣列，驗證hw8simd_t.c用

二、執行環境

  Windows 11 開啟 Virtualbox 7.2 版，開啟 Ubuntu 22.04 LTS Live Server 版，進入 bashi 執行程式。

  CPU型號：model name	: Intel(R) Core(TM) Ultra 5 125H
  flags		: fpu vme de pse tsc msr pae mce cx8 apic sep mtrr pge mca cmov pat pse36 clflush mmx fxsr sse sse2 ht syscall nx rdtscp lm constant_tsc rep_good nopl xtopology nonstop_tsc cpuid tsc_known_freq pni pclmulqdq ssse3 fma cx16 pcid sse4_1 sse4_2 movbe popcnt aes xsave avx f16c rdrand hypervisor lahf_lm abm 3dnowprefetch invpcid_single ibrs_enhanced fsgsbase bmi1 avx2 bmi2 invpcid rdseed adx clflushopt sha_ni arat md_clear flush_l1d arch_capabilities

  記憶體：
               total        used        free      shared  buff/cache   available
Mem:           3.8Gi       217Mi       2.7Gi       1.0Mi       955Mi       3.4Gi

  作業系統：Windows 11

三、執行時間
  Non-SIMD version:   0.017570878 seconds
  SIMD version:       0.001208143 seconds

四、如何編譯程式:
  編譯參數： -O2 -mavx2
  $ make clean; make

五、如何執行程式:
  $ ./hw8_t.exe 執行 Non-SIMD 版本
  $ ./hw8simd_t.exe 執行 SIMD 版本 
  分別產出output.txt, output_simd.txt可以比較(浮點數運算因計算先後會有出入)


六、使用的指令

七、其他


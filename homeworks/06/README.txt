Homework #6
414410068 丁家駿

README.txt: 這個檔案 
hw6_test.s: main function
maxpool.s: function maxPool2x2
Makefile: make script

如何編譯程式: 
	$ make clean; make

程式的執行環境:
	一、Windows 11 執行 Virtualbox 7.2 版開啟 Ubuntu 22.04 LTS Live Server 版，進入 bash；
	二、startx 執行 openbox 跑簡易桌面；
	三、執行 arm-none-eabi-insight
	
如何執行程式:
	執行以下指令觀察：arm-none-eabi-insight hw6.exe & 
	
預期結果：

    輸入(固定在程式當中)
        1 2 3 4 5
        6 7 8 9 0
        3 2 1 4 2
        1 2 0 4 5
        9 2 8 4 1

    輸出
        Console Window 印出
		7 9 5 
		3 4 5 
		9 8 1


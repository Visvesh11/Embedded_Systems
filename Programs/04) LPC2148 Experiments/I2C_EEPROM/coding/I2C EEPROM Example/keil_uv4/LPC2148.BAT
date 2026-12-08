SET PATH=D:\working\software\keiluv4\ARM\BIN40;C:\Program Files\Common Files\Microsoft Shared\Windows Live;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Program Files\Windows Live\Shared;C:\Program Files\doxygen\bin;c:\python33;c:\python33\scripts;C:\Program Files\Microchip\MPLAB C32 Suite\bin;C:\Program Files\Flash Magic;C:\Program Files\Java\jdk1.7.0_05\bin;%MYSQL_HOME%\bin;D:\Program Files\apache-ant-1.9.0\bin;C:\Windows\System32\ipconfig.exe;D:\Program Files\doxygen\bin
SET ARMCC41INC=D:\working\software\keiluv4\ARM\RV31\Inc
SET ARMCC41LIB=D:\working\software\keiluv4\ARM\RV31\Lib
SET CPU_TYPE=LPC2148
SET CPU_VENDOR=NXP (founded by Philips)
SET UV2_TARGET=LPC2148
SET CPU_CLOCK=0x00B71B00
"D:\working\software\keiluv4\ARM\BIN40\ArmAsm" --Via ".\obj\startup._ia"
"D:\working\software\keiluv4\ARM\BIN40\ArmCC" --Via ".\lst\main._ip"
"D:\working\software\keiluv4\ARM\BIN40\ArmCC" --Via ".\obj\main.__i"
"D:\working\software\keiluv4\ARM\BIN40\ArmLink" --Via ".\obj\i2c_eep_example.lnp"
D:\working\software\keiluv4\ARM\BIN40\fromelf.exe ".\obj\i2c_eep_example.axf" --i32combined --output ".\obj\i2c_eep_example.hex"

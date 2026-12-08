SET RVCT40INC=C:\Keil_v5\ARM\RV31\INC
SET RVCT40LIB=C:\Keil_v5\ARM\RV31\LIB
SET CPU_TYPE=LPC2148
SET CPU_VENDOR=NXP (founded by Philips)
SET UV2_TARGET=LPC2148
SET CPU_CLOCK=0x00000000
"C:\Keil_v5\ARM\BIN40\ArmAsm" --Via ".\obj\startup._ia"
"C:\Keil_v5\ARM\BIN40\ArmCC" --Via ".\lst\main._ip"
"C:\Keil_v5\ARM\BIN40\ArmCC" --Via ".\obj\main.__i"
"C:\Keil_v5\ARM\BIN40\ArmLink" --Via ".\obj\pwm_example.lnp"
C:\Keil_v5\ARM\BIN40\fromelf.exe ".\obj\pwm_example.axf" --i32combined --output ".\obj\pwm_example.hex"

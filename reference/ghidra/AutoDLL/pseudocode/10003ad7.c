/* Ghidra pseudocode, not original source. Address: 10003ad7 */


void FUN_10003ad7(void)

{
  code *pcVar1;
  int local_10 [3];
  
  FUN_10003a2c(local_10);
  FUN_100047f6(local_10,&DAT_1001c840);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* Ghidra pseudocode, not original source. Address: 1000bff9 */


bool FUN_1000bff9(void)

{
  uint uVar1;
  void *this;
  int local_8;
  
  local_8 = 0;
  uVar1 = FUN_1000bfe6();
  if ((char)uVar1 == '\0') {
    FUN_1000d80b(this,&local_8);
  }
  return local_8 != 1;
}


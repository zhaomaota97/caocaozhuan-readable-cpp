/* Ghidra pseudocode, not original source. Address: 004400a2 */

undefined4 __fastcall FUN_004400a2(int *param_1)

{
  char cVar1;
  undefined4 local_8;
  
  cVar1 = FUN_0043b470(param_1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    local_8 = 1;
  }
  else {
    local_8 = 0;
  }
  return local_8;
}


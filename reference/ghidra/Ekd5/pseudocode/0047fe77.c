/* Ghidra pseudocode, not original source. Address: 0047fe77 */

char __cdecl FUN_0047fe77(undefined *param_1,char param_2,byte param_3,int param_4)

{
  char cVar1;
  
  cVar1 = param_2 != '\0';
  if ((bool)cVar1) {
    (*(code *)param_1)(param_2);
  }
  if ((param_3 & 0x20) != 0) {
    cVar1 = cVar1 + '\x01';
    (*(code *)param_1)(param_4 + 0x58);
  }
  return cVar1;
}


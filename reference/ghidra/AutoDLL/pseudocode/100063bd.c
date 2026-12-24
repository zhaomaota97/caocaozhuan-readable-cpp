/* Ghidra pseudocode, not original source. Address: 100063bd */


undefined2 **** __cdecl
FUN_100063bd(uint param_1,undefined4 param_2,undefined2 ****param_3,undefined2 ****param_4,
            int param_5,int *param_6,undefined4 param_7)

{
  undefined2 ****ppppuVar1;
  
  if (param_5 == 0) {
    *(undefined1 *)(param_6 + 7) = 1;
    param_6[6] = 0x16;
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,param_6);
  }
  else {
    if ((param_3 == (undefined2 ****)0x0) || (param_4 == (undefined2 ****)0x0)) {
      *(undefined1 *)(param_6 + 7) = 1;
      param_6[6] = 0x16;
    }
    else {
      ppppuVar1 = FUN_1000623a(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
      if ((int)ppppuVar1 < 0) {
        *(undefined2 *)param_3 = 0;
      }
      if (ppppuVar1 != (undefined2 ****)0xfffffffe) {
        return ppppuVar1;
      }
      *(undefined1 *)(param_6 + 7) = 1;
      param_6[6] = 0x22;
    }
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,param_6);
  }
  return (undefined2 ****)0xffffffff;
}


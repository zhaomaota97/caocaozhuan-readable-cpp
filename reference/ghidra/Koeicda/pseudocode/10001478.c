/* Ghidra pseudocode, not original source. Address: 10001478 */


/* Library Function - Single Match
    __cinit
   
   Library: Visual Studio 2003 Release */

int __cdecl __cinit(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_10009130 != (code *)0x0) {
    (*DAT_10009130)(param_1);
  }
  iVar1 = 0;
  puVar2 = &DAT_1000800c;
  do {
    if (iVar1 != 0) {
      return iVar1;
    }
    if ((code *)*puVar2 != (code *)0x0) {
      iVar1 = (*(code *)*puVar2)();
    }
    puVar2 = puVar2 + 1;
  } while (puVar2 < &DAT_10008018);
  if (iVar1 == 0) {
    _atexit((_func_4879 *)&LAB_10002085);
    puVar2 = &DAT_10008000;
    do {
      if ((code *)*puVar2 != (code *)0x0) {
        (*(code *)*puVar2)();
      }
      puVar2 = puVar2 + 1;
    } while (puVar2 < &DAT_10008008);
    iVar1 = 0;
  }
  return iVar1;
}


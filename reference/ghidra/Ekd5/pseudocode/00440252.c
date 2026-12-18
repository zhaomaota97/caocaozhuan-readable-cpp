/* Ghidra pseudocode, not original source. Address: 00440252 */

bool __fastcall FUN_00440252(void *param_1)

{
  char cVar1;
  int iVar2;
  bool bVar3;
  
  bVar3 = false;
  if (*(char *)((int)param_1 + 8) == -1) {
    iVar2 = FUN_0043b420((char *)((int)param_1 + 9),(char *)((int)param_1 + 6));
    if (iVar2 != 0) {
      cVar1 = FUN_00425ad0((int)param_1);
      if ((cVar1 == '\0') || (cVar1 = FUN_00425ad0((int)param_1), cVar1 == '\x04')) {
        FUN_004065a0((void *)((int)param_1 + 9),(undefined1 *)((int)param_1 + 6));
        FUN_00442669(param_1,3);
      }
      bVar3 = true;
    }
  }
  else {
    iVar2 = FUN_004402fc(CONCAT31((int3)((uint)param_1 >> 8),*(undefined1 *)((int)param_1 + 4)),
                         *(byte *)((int)param_1 + 8));
    bVar3 = iVar2 != 0;
  }
  return bVar3;
}


/* Ghidra pseudocode, not original source. Address: 0045602b */

int __fastcall FUN_0045602b(int *param_1)

{
  char cVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = FUN_00456079(*param_1);
  if (((puVar2 != (undefined *)0xffffffff) && (cVar1 = FUN_00418c90((int)puVar2), cVar1 == '\x02'))
     && (iVar3 = FUN_00472c90((int)puVar2), iVar3 != 0)) {
    return *param_1;
  }
  return 0xffff;
}


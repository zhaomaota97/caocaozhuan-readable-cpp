/* Ghidra pseudocode, not original source. Address: 00418f5c */

undefined4 __thiscall FUN_00418f5c(void *this,uint *param_1,undefined2 param_2)

{
  LPCSTR pCVar1;
  DWORD DVar2;
  DWORD DVar3;
  LPSECURITY_ATTRIBUTES p_Var4;
  DWORD DVar5;
  DWORD DVar6;
  HANDLE pvVar7;
  DWORD local_c;
  int local_8;
  
  switch(param_2) {
  case 0:
    local_c = 0x80000000;
    break;
  case 1:
    local_c = 0x40000000;
    break;
  case 2:
    local_c = 0xc0000000;
    break;
  default:
    local_c = 0x80000000;
    break;
  case 4:
    local_c = 0x80000000;
    break;
  case 5:
    local_c = 0x40000000;
    break;
  case 6:
    local_c = 0xc0000000;
  }
  if (*(int *)this == 0) {
    local_8 = 0;
    while( true ) {
      pvVar7 = (HANDLE)0x0;
      DVar6 = 0x80;
      DVar5 = 3;
      p_Var4 = (LPSECURITY_ATTRIBUTES)0x0;
      DVar3 = 1;
      DVar2 = local_c;
      pCVar1 = (LPCSTR)FUN_00418ed4(param_1);
      pvVar7 = CreateFileA(pCVar1,DVar2,DVar3,p_Var4,DVar5,DVar6,pvVar7);
      *(HANDLE *)this = pvVar7;
      if ((*(int *)this != -1) || (*(undefined4 *)this = 0, 5 < local_8)) break;
      local_8 = local_8 + 1;
    }
    if (*(int *)this == 0) {
      if (local_c == 0x40000000) {
        return 0;
      }
      local_8 = 0;
      while( true ) {
        pvVar7 = (HANDLE)0x0;
        DVar6 = 0x80;
        DVar5 = 3;
        p_Var4 = (LPSECURITY_ATTRIBUTES)0x0;
        DVar3 = 1;
        DVar2 = local_c;
        pCVar1 = (LPCSTR)FUN_00418f06(param_1);
        pvVar7 = CreateFileA(pCVar1,DVar2,DVar3,p_Var4,DVar5,DVar6,pvVar7);
        *(HANDLE *)this = pvVar7;
        if (*(int *)this != -1) break;
        *(undefined4 *)this = 0;
        if (5 < local_8) {
          return 0;
        }
        local_8 = local_8 + 1;
      }
    }
  }
  return 1;
}


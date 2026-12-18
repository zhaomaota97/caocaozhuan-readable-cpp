/* Ghidra pseudocode, not original source. Address: 0040b19e */

int __thiscall
FUN_0040b19e(void *this,HMODULE param_1,int param_2,int param_3,int param_4,int param_5)

{
  HIMAGELIST p_Var1;
  HBITMAP pHVar2;
  HBITMAP pHVar3;
  int iVar4;
  uint local_4c;
  int local_40 [7];
  int local_24;
  int local_20;
  undefined4 local_1c;
  int local_18;
  UINT local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485002;
  local_10 = ExceptionList;
  local_1c = 0;
  if (param_4 == 0) {
    local_18 = 0x10;
  }
  else if (param_4 == 1) {
    local_18 = 0x20;
  }
  else {
    local_1c = 1;
    local_18 = param_4;
  }
  ExceptionList = &local_10;
  local_20 = local_18;
  FUN_0040b830(local_40);
  local_8 = 0;
  local_14 = 0xfe;
  if (param_3 != 0) {
    local_14 = 0xff;
  }
  if (*(int *)this != 0) {
    ImageList_Destroy(*(HIMAGELIST *)this);
  }
  p_Var1 = ImageList_Create(local_18,local_18,local_14,param_2,param_2);
  *(HIMAGELIST *)this = p_Var1;
  if (*(int *)this == 0) {
    FUN_00474bd7(&DAT_00486ef0);
  }
  local_24 = param_5 + -100;
  iVar4 = param_2 + local_24;
  for (; local_24 < iVar4; local_24 = local_24 + 1) {
    if (param_4 < 2) {
      local_4c = param_4 + 100 + local_24 * 2;
    }
    else {
      local_4c = local_24 + 100;
    }
    FUN_0040971d(local_40,param_1,local_4c);
    if (param_3 == 0) {
      pHVar3 = (HBITMAP)0x0;
      pHVar2 = (HBITMAP)FUN_0040a51c(local_40);
      ImageList_Add(*(HIMAGELIST *)this,pHVar2,pHVar3);
    }
    else {
      pHVar2 = (HBITMAP)FUN_0040a58a(local_40,'\0');
      pHVar3 = (HBITMAP)FUN_0040a51c(local_40);
      ImageList_Add(*(HIMAGELIST *)this,pHVar3,pHVar2);
    }
    FUN_00409caa(local_40);
  }
  iVar4 = *(int *)this;
  local_8 = 0xffffffff;
  FUN_0040b890(local_40);
  ExceptionList = local_10;
  return iVar4;
}


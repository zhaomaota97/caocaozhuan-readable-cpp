/* Ghidra pseudocode, not original source. Address: 004217ff */

void __thiscall FUN_004217ff(void *this,uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint local_10;
  undefined4 local_c;
  undefined2 local_8;
  undefined1 local_6;
  
  local_10 = DAT_0048b88c;
  local_c = DAT_0048b890;
  local_8 = DAT_0048b894;
  local_6 = DAT_0048b896;
  wsprintfA((LPSTR)&local_10,s_MCALL_02u_E5_0048b898,(param_1 & 0xff) % 100,this);
  uVar2 = 0x44c00;
  iVar1 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_00402f7f(&DAT_00492788,&local_10,iVar1,uVar2);
  return;
}


/* Ghidra pseudocode, not original source. Address: 00435bf2 */

undefined1 * __thiscall
FUN_00435bf2(void *this,undefined1 param_1,undefined1 param_2,undefined1 *param_3,char param_4)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  byte local_c [4];
  uint local_8;
  
  FUN_00418cd0(local_c,param_1,param_2);
  iVar4 = FUN_00435cd1(local_c);
  if (iVar4 == 0) {
    return param_3;
  }
  bVar1 = FUN_00435884(local_c);
  local_8 = CONCAT31(local_8._1_3_,bVar1);
  if (bVar1 == 0xff) {
    return param_3;
  }
  if (param_4 == '\0') {
    bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    bVar3 = FUN_00406710((int)this);
    if (CONCAT31(extraout_var,bVar2) != CONCAT31(extraout_var_00,bVar3)) goto LAB_00435cb6;
  }
  if (param_4 == '\x01') {
    bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
    bVar3 = FUN_00406710((int)this);
    if (CONCAT31(extraout_var_01,bVar2) == CONCAT31(extraout_var_02,bVar3)) goto LAB_00435cb6;
  }
  if (param_4 != '\x02') {
    return param_3;
  }
LAB_00435cb6:
  *param_3 = (undefined1)local_8;
  return param_3 + 1;
}


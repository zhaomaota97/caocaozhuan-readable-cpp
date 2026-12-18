/* Ghidra pseudocode, not original source. Address: 0047df7b */

void __cdecl FUN_0047df7b(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  iVar2 = FUN_0047d689(&local_14,param_1,&DAT_004bd120 + DAT_004bd044 * 4);
  if (iVar2 == 0) {
    return;
  }
  iVar3 = (local_c - local_14) + 1;
  iVar2 = (local_8 - local_10) + 1;
  if (((param_1[1] == local_10) && (*param_1 <= local_14)) && (local_c <= param_1[2])) {
    FUN_0047d77b(&local_14);
    FUN_0047c883(local_14,local_10,iVar3,1);
  }
  if ((*param_1 == local_14) && (param_1[1] <= local_10)) {
    if (param_1[3] < local_8) goto LAB_0047e066;
    FUN_0047d89b(&local_14);
    FUN_0047c883(local_14,local_10,1,iVar2);
  }
  iVar1 = local_10;
  local_10 = iVar1;
  if ((param_1[3] == local_8) && (*param_1 <= local_14)) {
    if (param_1[2] < local_c) {
      return;
    }
    local_10 = local_8;
    FUN_0047d77b(&local_14);
    FUN_0047c883(local_14,local_10,iVar3,1);
    local_10 = iVar1;
  }
LAB_0047e066:
  if (((param_1[2] == local_c) && (param_1[1] <= local_10)) && (local_8 <= param_1[3])) {
    local_14 = local_c;
    FUN_0047d89b(&local_14);
    FUN_0047c883(local_14,local_10,1,iVar2);
  }
  return;
}


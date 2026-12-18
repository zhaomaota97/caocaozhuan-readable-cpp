/* Ghidra pseudocode, not original source. Address: 0047d4be */

void __cdecl FUN_0047d4be(int param_1,int param_2,int param_3,int param_4,uint param_5)

{
  int iVar1;
  int iVar2;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_14 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_c = (&DAT_004b8598)[DAT_004bd044 * 2] + param_3;
  local_10 = param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  local_8 = param_4 + (&DAT_004b859c)[DAT_004bd044 * 2];
  FUN_0047d723(param_5);
  if (param_1 == param_3) {
    if (local_14 < (int)(&DAT_004bd120)[DAT_004bd044 * 4]) {
      return;
    }
    if ((int)(&DAT_004bd128)[DAT_004bd044 * 4] < local_14) {
      return;
    }
    if (local_8 < local_10) {
      local_10 = param_4 + (&DAT_004b859c)[DAT_004bd044 * 2];
      local_8 = (&DAT_004b859c)[DAT_004bd044 * 2] + param_2;
    }
    if (local_10 < *(int *)(&DAT_004bd124 + DAT_004bd044 * 0x10)) {
      local_10 = *(int *)(&DAT_004bd124 + DAT_004bd044 * 0x10);
    }
    if ((int)(&DAT_004bd12c)[DAT_004bd044 * 4] < local_8) {
      local_8 = (&DAT_004bd12c)[DAT_004bd044 * 4];
    }
    local_24 = local_14;
    iVar1 = (local_8 - local_10) + 1;
    iVar2 = 1;
    local_20 = local_10;
    FUN_0047d89b(&local_14);
  }
  else if (param_2 == param_4) {
    if (local_10 < *(int *)(&DAT_004bd124 + DAT_004bd044 * 0x10)) {
      return;
    }
    if ((int)(&DAT_004bd12c)[DAT_004bd044 * 4] < local_10) {
      return;
    }
    if (local_c < local_14) {
      local_14 = param_3 + (&DAT_004b8598)[DAT_004bd044 * 2];
      local_c = (&DAT_004b8598)[DAT_004bd044 * 2] + param_1;
    }
    if (local_14 < (int)(&DAT_004bd120)[DAT_004bd044 * 4]) {
      local_14 = (&DAT_004bd120)[DAT_004bd044 * 4];
    }
    if ((int)(&DAT_004bd128)[DAT_004bd044 * 4] < local_c) {
      local_c = (&DAT_004bd128)[DAT_004bd044 * 4];
    }
    iVar2 = (local_c - local_14) + 1;
    iVar1 = 1;
    local_20 = local_10;
    local_24 = local_14;
    FUN_0047d77b(&local_14);
  }
  else {
    if (local_14 < local_c) {
      local_24 = local_14;
      local_1c = local_c;
    }
    else {
      local_24 = local_c;
      local_1c = local_14;
    }
    if (local_10 < local_8) {
      local_20 = local_10;
      local_18 = local_8;
    }
    else {
      local_20 = local_8;
      local_18 = local_10;
    }
    iVar2 = FUN_0047d689(&local_24,&local_24,&DAT_004bd120 + DAT_004bd044 * 4);
    if (iVar2 == 0) {
      return;
    }
    FUN_0047da09(&local_14);
    iVar2 = (local_1c - local_24) + 1;
    iVar1 = (local_18 - local_20) + 1;
  }
  FUN_0047c883(local_24,local_20,iVar2,iVar1);
  return;
}


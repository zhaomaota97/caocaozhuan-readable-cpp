/* Ghidra pseudocode, not original source. Address: 0047dbc3 */

void __cdecl FUN_0047dbc3(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  iVar1 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_c = (&DAT_004b8598)[DAT_004bd044 * 2] + param_3;
  iVar2 = param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  local_8 = (&DAT_004b859c)[DAT_004bd044 * 2] + param_4;
  local_14 = iVar1;
  if (local_c < iVar1) {
    local_14 = local_c;
    local_c = iVar1;
  }
  local_10 = iVar2;
  if (local_8 < iVar2) {
    local_10 = local_8;
    local_8 = iVar2;
  }
  if (param_5 == 0) {
    FUN_0047dc50(&local_14);
  }
  else if (param_5 == 1) {
    FUN_0047d723(0xffff);
    FUN_0047df7b(&local_14);
  }
  else if (param_5 == 2) {
    FUN_0047dd8f(&local_14);
  }
  return;
}


/* Ghidra pseudocode, not original source. Address: 0047db25 */

void __cdecl FUN_0047db25(int param_1,int param_2,byte param_3)

{
  int iVar1;
  byte *pbVar2;
  
  if (((((int)(&DAT_004bd120)[DAT_004bd044 * 4] <= param_1) &&
       (param_1 <= (int)(&DAT_004bd128)[DAT_004bd044 * 4])) &&
      (*(int *)(&DAT_004bd124 + DAT_004bd044 * 0x10) <= param_2)) &&
     (param_2 <= (int)(&DAT_004bd12c)[DAT_004bd044 * 4])) {
    pbVar2 = (byte *)FUN_0047d308(param_1,param_2);
    iVar1 = (&DAT_004ba3e0)[DAT_004bd044];
    if (iVar1 != 0) {
      if (iVar1 == 1) {
        *pbVar2 = *pbVar2 ^ param_3;
        if ((&DAT_004b88b8)[DAT_004bd044] == 7) {
          return;
        }
        param_3 = *pbVar2 & 0xf | 0x10;
      }
      else {
        if (iVar1 == 2) {
          *pbVar2 = *pbVar2 & param_3;
          return;
        }
        if (iVar1 == 3) {
          *pbVar2 = *pbVar2 | param_3;
          return;
        }
        if (iVar1 == 4) {
          if (param_3 == 0) {
            return;
          }
        }
        else if (iVar1 != 5) {
          return;
        }
      }
    }
    *pbVar2 = param_3;
  }
  return;
}


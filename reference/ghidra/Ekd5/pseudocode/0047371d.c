/* Ghidra pseudocode, not original source. Address: 0047371d */

int __fastcall FUN_0047371d(int *param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint local_10;
  
  FUN_00425bc2(&DAT_00497fb0);
  iVar2 = FUN_00425c26(0x497fb0);
  iVar3 = FUN_00425c37(0x497fb0);
  local_10 = param_1[5];
  if ((((*param_1 <= iVar2) && (param_1[1] <= iVar3)) && (iVar2 < *param_1 + 0x10)) &&
     ((iVar3 < param_1[1] + param_1[2] && (iVar2 = FUN_00425c0d(&DAT_00497fb0), iVar2 == 1)))) {
    if ((iVar3 < param_1[1]) || (param_1[1] + 0x10 <= iVar3)) {
      if ((iVar3 < param_1[1] + 0x10) ||
         (iVar2 = FUN_00474290((int)param_1), param_1[1] + iVar2 <= iVar3)) {
        iVar2 = FUN_00474290((int)param_1);
        if ((iVar3 < param_1[1] + iVar2) ||
           (iVar2 = FUN_00474290((int)param_1), param_1[1] + 0x10 + iVar2 <= iVar3)) {
          iVar2 = FUN_00474290((int)param_1);
          if ((iVar3 < param_1[1] + 0x10 + iVar2) || (param_1[1] + -0x10 + param_1[2] <= iVar3)) {
            if ((param_1[1] + -0x10 + param_1[2] <= iVar3) &&
               ((iVar3 < param_1[1] + param_1[2] &&
                ((uint)param_1[5] < (uint)(param_1[4] - param_1[3]))))) {
              local_10 = local_10 + 1;
              FUN_00473ae5(param_1,4);
              FUN_00426066(0x497fb0);
              FUN_0042c600();
              FUN_00473ae5(param_1,3);
            }
          }
          else {
            if ((uint)(param_1[5] + param_1[3]) < (uint)(param_1[4] - param_1[3])) {
              local_10 = local_10 + param_1[3];
            }
            else {
              local_10 = param_1[4] - param_1[3];
            }
            FUN_0042c600();
          }
        }
        else {
          bVar1 = false;
          while (iVar2 = FUN_00425c0d(&DAT_00497fb0), iVar2 == 1) {
            FUN_00425bc2(&DAT_00497fb0);
            iVar2 = FUN_00425c26(0x497fb0);
            iVar3 = FUN_00425c37(0x497fb0);
            if ((((iVar2 < *param_1) || (iVar3 < param_1[1] + 0x10)) || (*param_1 + 0x10 <= iVar2))
               || (param_1[1] + -0x10 + param_1[2] <= iVar3)) break;
            local_10 = FUN_004742c0(param_1,iVar3);
            if (param_1[5] != local_10) {
              bVar1 = true;
            }
            FUN_00473a5b(param_1,local_10);
            if (bVar1) {
              FUN_00426066(0x497fb0);
              bVar1 = false;
            }
          }
        }
      }
      else {
        if ((uint)param_1[3] < (uint)param_1[5]) {
          local_10 = local_10 - param_1[3];
        }
        else {
          local_10 = 0;
        }
        FUN_0042c600();
      }
    }
    else if (param_1[5] != 0) {
      local_10 = local_10 - 1;
      FUN_00473ae5(param_1,2);
      FUN_00426066(0x497fb0);
      FUN_0042c600();
      FUN_00473ae5(param_1,1);
    }
  }
  FUN_00473a5b(param_1,local_10);
  return param_1[5];
}


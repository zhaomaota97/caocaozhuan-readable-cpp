/* Ghidra pseudocode, not original source. Address: 10007b98 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 __fastcall FUN_10007b98(__uint64 *param_1)

{
  int *piVar1;
  __uint64 *p_Var2;
  short sVar3;
  int iVar4;
  bool bVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  int *piVar9;
  void *this;
  int iVar10;
  undefined2 uVar11;
  int iVar12;
  bool bVar13;
  byte bVar14;
  int local_34;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  undefined8 local_1c;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_10015bc1;
  local_10 = ExceptionList;
  local_14 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  uVar6 = (uint)*(ushort *)((int)param_1 + 0x2e);
  iVar10 = 0;
  if (uVar6 < 0x65) {
    if (uVar6 == 100) {
LAB_10007c70:
      *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 0x10;
LAB_10007c74:
      piVar7 = (int *)FUN_10006dba(param_1,0);
    }
    else if (uVar6 < 0x54) {
      if (uVar6 == 0x53) {
LAB_10007c9d:
        piVar7 = (int *)FUN_100084a6((undefined4 *)param_1);
      }
      else {
        if (uVar6 != 0x41) {
          if (uVar6 == 0x43) {
LAB_10007c2a:
            piVar7 = (int *)FUN_10008349(param_1);
            goto LAB_10007cad;
          }
          if (((uVar6 != 0x45) && (uVar6 != 0x46)) &&
             (piVar7 = (int *)(uVar6 - 0x47), piVar7 != (int *)0x0)) goto LAB_10007cb1;
        }
LAB_10007c09:
        piVar7 = (int *)FUN_1000817c((uint *)param_1);
      }
    }
    else if (uVar6 == 0x58) {
      bVar14 = 1;
LAB_10007c3f:
      piVar7 = (int *)FUN_10006f4c(param_1,bVar14);
    }
    else {
      if (uVar6 != 0x5a) {
        if (uVar6 != 0x61) {
          piVar7 = (int *)(uVar6 - 99);
          if (piVar7 != (int *)0x0) goto LAB_10007cb1;
          goto LAB_10007c2a;
        }
        goto LAB_10007c09;
      }
      piVar7 = (int *)FUN_10008108(param_1);
    }
  }
  else if (uVar6 < 0x70) {
    if (uVar6 == 0x6f) {
      piVar7 = (int *)FUN_10008473(param_1);
    }
    else {
      if (((uVar6 == 0x65) || (uVar6 == 0x66)) || (uVar6 == 0x67)) goto LAB_10007c09;
      if (uVar6 == 0x69) goto LAB_10007c70;
      piVar7 = (int *)(uVar6 - 0x6e);
      if (piVar7 != (int *)0x0) goto LAB_10007cb1;
      piVar7 = (int *)FUN_100083ee((int)param_1);
    }
  }
  else {
    if (uVar6 != 0x70) {
      if (uVar6 == 0x73) goto LAB_10007c9d;
      if (uVar6 != 0x75) {
        piVar7 = (int *)(uVar6 - 0x78);
        if (piVar7 != (int *)0x0) goto LAB_10007cb1;
        bVar14 = 0;
        goto LAB_10007c3f;
      }
      goto LAB_10007c74;
    }
    piVar7 = (int *)FUN_10008490(param_1);
  }
LAB_10007cad:
  if ((char)piVar7 == '\0') {
LAB_10007cb1:
    ExceptionList = local_10;
    return (uint)piVar7 & 0xffffff00;
  }
  if (*(char *)((int)param_1 + 0x2c) != '\0') goto LAB_10008093;
  uVar6 = 0;
  local_1c = (ulonglong)local_1c._6_2_ << 0x30;
  local_20 = (byte *)0x0;
  if ((*(uint *)((int)param_1 + 0x1c) >> 4 & 1) != 0) {
    if ((*(uint *)((int)param_1 + 0x1c) >> 6 & 1) == 0) {
      if ((*(byte *)((int)param_1 + 0x1c) & 1) == 0) {
        if ((*(uint *)((int)param_1 + 0x1c) >> 1 & 1) != 0) {
          local_1c = CONCAT62(local_1c._2_6_,0x20);
          uVar6 = 1;
          local_20 = (byte *)0x1;
        }
        goto LAB_10007d10;
      }
      uVar11 = 0x2b;
    }
    else {
      uVar11 = 0x2d;
    }
    local_1c = CONCAT62(local_1c._2_6_,uVar11);
    local_20 = (byte *)0x1;
    uVar6 = 1;
  }
LAB_10007d10:
  sVar3 = *(short *)((int)param_1 + 0x2e);
  if (((sVar3 != 0x78) && (sVar3 != 0x58)) ||
     (bVar13 = true, (*(uint *)((int)param_1 + 0x1c) >> 5 & 1) == 0)) {
    bVar13 = false;
  }
  if ((sVar3 == 0x61) || (bVar5 = false, sVar3 == 0x41)) {
    bVar5 = true;
  }
  local_24 = (int *)0x30;
  if ((bVar13) || (bVar5)) {
    *(undefined2 *)((int)&local_1c + uVar6 * 2) = 0x30;
    if ((sVar3 == 0x58) || (uVar11 = 0x78, sVar3 == 0x41)) {
      uVar11 = 0x58;
    }
    *(undefined2 *)((int)&local_1c + uVar6 * 2 + 2) = uVar11;
    uVar6 = uVar6 + 2;
    local_20 = (byte *)uVar6;
  }
  iVar8 = ((int)param_1[4] - *(int *)((int)param_1 + 0x34)) - uVar6;
  if (((*(byte *)((int)param_1 + 0x1c) & 0xc) == 0) && (0 < iVar8)) {
    iVar12 = *(int *)((int)param_1 + 0x14);
    do {
      iVar4 = (int)param_1[0x89];
      if (*(int *)(iVar4 + 8) == *(int *)(iVar4 + 4)) {
        if (*(char *)(iVar4 + 0xc) == '\0') {
          iVar12 = -1;
        }
        else {
          iVar12 = iVar12 + 1;
        }
        *(int *)((int)param_1 + 0x14) = iVar12;
      }
      else {
        *(int *)((int)param_1 + 0x14) = iVar12 + 1;
        *(int *)(iVar4 + 8) = *(int *)(iVar4 + 8) + 1;
        *(undefined2 *)**(undefined4 **)(param_1 + 0x89) = 0x20;
        **(int **)(param_1 + 0x89) = **(int **)(param_1 + 0x89) + 2;
      }
      iVar12 = *(int *)((int)param_1 + 0x14);
      uVar6 = (uint)local_20;
    } while ((iVar12 != -1) && (iVar10 = iVar10 + 1, iVar10 < iVar8));
  }
  iVar10 = 0;
  piVar1 = (int *)((int)param_1 + 0x14);
  FUN_100086b7(param_1 + 0x89,(uint *)&local_1c,uVar6,piVar1);
  if (((*(uint *)((int)param_1 + 0x1c) >> 3 & 1) != 0) &&
     (((*(uint *)((int)param_1 + 0x1c) >> 2 & 1) == 0 && (local_28 = (int *)0x0, 0 < iVar8)))) {
    iVar12 = *piVar1;
    do {
      iVar4 = (int)param_1[0x89];
      if (*(int *)(iVar4 + 8) == *(int *)(iVar4 + 4)) {
        if (*(char *)(iVar4 + 0xc) == '\0') {
          iVar12 = -1;
        }
        else {
          iVar12 = iVar12 + 1;
        }
        *piVar1 = iVar12;
      }
      else {
        *piVar1 = iVar12 + 1;
        *(int *)(iVar4 + 8) = *(int *)(iVar4 + 8) + 1;
        *(short *)**(undefined4 **)(param_1 + 0x89) = (short)local_24;
        **(int **)(param_1 + 0x89) = **(int **)(param_1 + 0x89) + 2;
      }
      iVar12 = *piVar1;
    } while ((iVar12 != -1) && (iVar10 = iVar10 + 1, iVar10 < iVar8));
  }
  iVar10 = 0;
  local_8 = 0;
  if (((char)param_1[7] == '\0') && (0 < *(int *)((int)param_1 + 0x34))) {
    local_28 = *(int **)(param_1 + 1);
    if ((char)local_28[5] == '\0') {
      FUN_10008610(local_28);
    }
    if (*(int *)(local_28[3] + 8) == 0xfde9) {
      local_28 = *(int **)(param_1 + 6);
      piVar9 = *(int **)((int)param_1 + 0x34);
      local_1c = 0;
      local_24 = (int *)0x0;
      piVar7 = (int *)0x0;
      if (piVar9 != (int *)0x0) {
        do {
          local_20 = (byte *)0x0;
          this = (void *)((local_24 != (int *)((int)piVar9 + -1)) + 1);
          piVar7 = (int *)FUN_1000babd(this,(ushort *)&local_20,&local_28,(uint)this,
                                       (uint *)&local_1c,(int)param_1[1]);
          if (piVar7 == (int *)0xffffffff) goto LAB_10008013;
          p_Var2 = param_1 + 0x89;
          iVar12 = (int)*p_Var2;
          if (*(int *)(iVar12 + 8) == *(int *)(iVar12 + 4)) {
            if (*(char *)(iVar12 + 0xc) == '\0') {
              *piVar1 = -1;
            }
            else {
              *piVar1 = *piVar1 + 1;
            }
          }
          else {
            *piVar1 = *piVar1 + 1;
            *(int *)(iVar12 + 8) = *(int *)(iVar12 + 8) + 1;
            *(ushort *)**(undefined4 **)p_Var2 = (ushort)local_20;
            **(int **)p_Var2 = **(int **)p_Var2 + 2;
          }
          if (piVar7 == (int *)0x2) {
            iVar12 = (int)*p_Var2;
            if (*(int *)(iVar12 + 8) == *(int *)(iVar12 + 4)) {
              if (*(char *)(iVar12 + 0xc) == '\0') {
                *piVar1 = -1;
              }
              else {
                *piVar1 = *piVar1 + 1;
              }
            }
            else {
              *piVar1 = *piVar1 + 1;
              *(int *)(iVar12 + 8) = *(int *)(iVar12 + 8) + 1;
              *(undefined2 *)**(undefined4 **)p_Var2 = local_20._2_2_;
              **(int **)p_Var2 = **(int **)p_Var2 + 2;
            }
            local_24 = (int *)((int)local_24 + 1);
          }
          piVar9 = *(int **)((int)param_1 + 0x34);
          local_24 = (int *)((int)local_24 + 1);
          piVar7 = piVar9;
        } while (local_24 != piVar9);
      }
    }
    else {
      local_28 = *(int **)(param_1 + 1);
      if ((char)local_28[5] == '\0') {
        FUN_10008610(local_28);
      }
      local_20 = *(byte **)(param_1 + 6);
      local_34 = 0;
      bVar13 = *(int *)((int)param_1 + 0x34) == 0;
      while (piVar7 = local_28, !bVar13) {
        local_24 = (int *)((uint)local_24 & 0xffff0000);
        piVar7 = (int *)FUN_1000b724((LPWSTR)&local_24,local_20,*(uint *)(local_28[3] + 4),
                                     *(int **)(param_1 + 1));
        local_1c = CONCAT44(piVar7,(uint)local_1c);
        if ((int)piVar7 < 1) goto LAB_10008013;
        p_Var2 = param_1 + 0x89;
        iVar12 = (int)*p_Var2;
        if (*(int *)(iVar12 + 8) == *(int *)(iVar12 + 4)) {
          if (*(char *)(iVar12 + 0xc) == '\0') {
            *piVar1 = -1;
          }
          else {
            *piVar1 = *piVar1 + 1;
          }
        }
        else {
          *piVar1 = *piVar1 + 1;
          *(int *)(iVar12 + 8) = *(int *)(iVar12 + 8) + 1;
          *(short *)**(undefined4 **)p_Var2 = (short)local_24;
          **(int **)p_Var2 = **(int **)p_Var2 + 2;
        }
        local_20 = local_20 + (int)piVar7;
        local_34 = local_34 + 1;
        bVar13 = local_34 == *(int *)((int)param_1 + 0x34);
      }
    }
  }
  else {
    piVar7 = (int *)FUN_100086b7(param_1 + 0x89,*(uint **)(param_1 + 6),
                                 *(uint *)((int)param_1 + 0x34),piVar1);
  }
  goto LAB_1000802d;
LAB_10008013:
  *piVar1 = -1;
LAB_1000802d:
  iVar12 = *(int *)((int)param_1 + 0x14);
  if (((-1 < iVar12) &&
      (piVar7 = (int *)(*(uint *)((int)param_1 + 0x1c) >> 2), ((uint)piVar7 & 1) != 0)) &&
     (piVar1 = (int *)((int)param_1 + 0x14), 0 < iVar8)) {
    do {
      iVar4 = (int)param_1[0x89];
      if (*(int *)(iVar4 + 8) == *(int *)(iVar4 + 4)) {
        if (*(char *)(iVar4 + 0xc) == '\0') {
          iVar12 = -1;
        }
        else {
          iVar12 = iVar12 + 1;
        }
        *piVar1 = iVar12;
        piVar7 = piVar1;
      }
      else {
        *piVar1 = iVar12 + 1;
        *(int *)(iVar4 + 8) = *(int *)(iVar4 + 8) + 1;
        *(undefined2 *)**(undefined4 **)(param_1 + 0x89) = 0x20;
        piVar7 = *(int **)(param_1 + 0x89);
        *piVar7 = *piVar7 + 2;
      }
      iVar12 = *piVar1;
    } while ((iVar12 != -1) && (iVar10 = iVar10 + 1, iVar10 < iVar8));
  }
LAB_10008093:
  ExceptionList = local_10;
  return CONCAT31((int3)((uint)piVar7 >> 8),1);
}


/* Ghidra pseudocode, not original source. Address: 100077b6 */


undefined4 __fastcall FUN_100077b6(__uint64 *param_1)

{
  ushort uVar1;
  int iVar2;
  __uint64 _Var3;
  bool bVar4;
  byte bVar5;
  char cVar6;
  int iVar7;
  __uint64 *p_Var8;
  uint uVar10;
  int *piVar11;
  undefined4 uVar9;
  
  bVar4 = FUN_10008686(param_1 + 0x89,*(int **)(param_1 + 1));
  if (bVar4) {
    if (*(int *)((int)param_1 + 0xc) != 0) {
      iVar7 = (int)param_1[0x8a] + 1;
      *(int *)(param_1 + 0x8a) = iVar7;
      do {
        if (iVar7 == 2) {
          return *(undefined4 *)((int)param_1 + 0x14);
        }
        *(undefined4 *)((int)param_1 + 0x34) = 0;
        *(undefined1 *)(param_1 + 3) = 0;
        uVar1 = **(ushort **)((int)param_1 + 0xc);
        *(ushort **)((int)param_1 + 0xc) = *(ushort **)((int)param_1 + 0xc) + 1;
        *(ushort *)((int)param_1 + 0x2e) = uVar1;
        while (uVar1 != 0) {
          uVar10 = (uint)uVar1;
          iVar7 = *(int *)((int)param_1 + 0x14);
          if (iVar7 < 0) break;
          bVar5 = FUN_100075e4(uVar10,(byte)param_1[3]);
          *(byte *)(param_1 + 3) = bVar5;
          if (7 < bVar5) {
            _Var3 = param_1[1];
            *(undefined1 *)((int)_Var3 + 0x1c) = 1;
            *(undefined4 *)((int)_Var3 + 0x18) = 0x16;
            piVar11 = *(int **)(param_1 + 1);
            goto LAB_100079dc;
          }
          switch(bVar5) {
          case 0:
            *(undefined1 *)(param_1 + 7) = 1;
            p_Var8 = param_1 + 0x89;
            iVar2 = (int)*p_Var8;
            if (*(int *)(iVar2 + 8) == *(int *)(iVar2 + 4)) {
              if (*(char *)(iVar2 + 0xc) == '\0') {
                *(undefined4 *)((int)param_1 + 0x14) = 0xffffffff;
              }
              else {
                *(int *)((int)param_1 + 0x14) = iVar7 + 1;
              }
            }
            else {
              *(int *)((int)param_1 + 0x14) = iVar7 + 1;
              *(int *)(iVar2 + 8) = *(int *)(iVar2 + 8) + 1;
              *(ushort *)**(undefined4 **)p_Var8 = uVar1;
              **(int **)p_Var8 = **(int **)p_Var8 + 2;
            }
            break;
          case 1:
            *(undefined4 *)(param_1 + 4) = 0;
            *(undefined4 *)((int)param_1 + 0x1c) = 0;
            *(undefined4 *)((int)param_1 + 0x24) = 0xffffffff;
            *(undefined4 *)(param_1 + 5) = 0;
            *(undefined1 *)((int)param_1 + 0x2c) = 0;
            *(undefined1 *)(param_1 + 7) = 0;
            break;
          case 2:
            if (uVar10 == 0x20) {
              *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 2;
            }
            else if (uVar10 == 0x23) {
              *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 0x20;
            }
            else if (uVar10 == 0x2b) {
              *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 1;
            }
            else if (uVar10 == 0x2d) {
              *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 4;
            }
            else if (uVar10 == 0x30) {
              *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 8;
            }
            break;
          case 3:
            if (uVar1 == 0x2a) {
              piVar11 = *(int **)(param_1 + 2);
              *(int **)(param_1 + 2) = piVar11 + 1;
              iVar7 = *piVar11;
              *(int *)(param_1 + 4) = iVar7;
              if (iVar7 < 0) {
                *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 4;
                *(int *)(param_1 + 4) = -iVar7;
              }
              goto LAB_10007926;
            }
            p_Var8 = param_1 + 4;
LAB_10007901:
            uVar9 = FUN_1000773c(param_1,(uint *)p_Var8);
            cVar6 = (char)uVar9;
            goto LAB_10007965;
          case 4:
            *(undefined4 *)((int)param_1 + 0x24) = 0;
            break;
          case 5:
            if (uVar1 != 0x2a) {
              p_Var8 = (__uint64 *)((int)param_1 + 0x24);
              goto LAB_10007901;
            }
            piVar11 = *(int **)(param_1 + 2);
            *(int **)(param_1 + 2) = piVar11 + 1;
            iVar7 = *piVar11;
            *(int *)((int)param_1 + 0x24) = iVar7;
            if (iVar7 < 0) {
              *(undefined4 *)((int)param_1 + 0x24) = 0xffffffff;
            }
LAB_10007926:
            cVar6 = '\x01';
            goto LAB_10007965;
          case 6:
            uVar10 = FUN_10007a0e(param_1);
            cVar6 = (char)uVar10;
            goto LAB_10007965;
          case 7:
            uVar9 = FUN_10007b98(param_1);
            cVar6 = (char)uVar9;
LAB_10007965:
            if (cVar6 == '\0') {
              return 0xffffffff;
            }
            break;
          default:
            goto LAB_100079e7;
          }
          uVar1 = **(ushort **)((int)param_1 + 0xc);
          *(ushort **)((int)param_1 + 0xc) = *(ushort **)((int)param_1 + 0xc) + 1;
          *(ushort *)((int)param_1 + 0x2e) = uVar1;
        }
        if (((char)param_1[3] != '\0') && ((char)param_1[3] != '\a')) break;
        *(int *)(param_1 + 0x8a) = (int)param_1[0x8a] + 1;
        iVar7 = (int)param_1[0x8a];
      } while( true );
    }
    _Var3 = param_1[1];
    *(undefined1 *)((int)_Var3 + 0x1c) = 1;
    *(undefined4 *)((int)_Var3 + 0x18) = 0x16;
    piVar11 = *(int **)(param_1 + 1);
LAB_100079dc:
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,piVar11);
  }
LAB_100079e7:
  return 0xffffffff;
}


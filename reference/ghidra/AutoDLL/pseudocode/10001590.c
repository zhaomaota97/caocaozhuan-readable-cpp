/* Ghidra pseudocode, not original source. Address: 10001590 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_10001590(void)

{
  int *piVar1;
  int iVar2;
  HANDLE pvVar3;
  int iVar4;
  uint uVar5;
  undefined *puVar6;
  BOOL BVar7;
  char cVar8;
  char cVar9;
  short *psVar10;
  char *pcVar11;
  char *pcVar12;
  int *lpAddress;
  char *pcVar13;
  int *piVar14;
  undefined4 *puVar15;
  undefined4 uVar16;
  uint *puVar17;
  DWORD local_428;
  uint local_424;
  DWORD local_420;
  uint local_41c;
  int *local_418;
  char *local_414;
  uint local_410;
  short *local_40c;
  undefined4 local_408 [256];
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  _memset(local_408,0,0x400);
  local_41c = 0;
  puVar17 = &local_41c;
  uVar16 = 0x400;
  puVar15 = local_408;
  pvVar3 = GetCurrentProcess();
  iVar4 = K32EnumProcessModules(pvVar3,puVar15,uVar16,puVar17);
  if (iVar4 != 0) {
    uVar5 = local_41c >> 2;
    local_424 = 0;
    local_410 = uVar5;
    if (uVar5 != 0) {
      do {
        if (0xff < local_424) {
          return;
        }
        local_40c = (short *)local_408[local_424];
        if ((((local_40c != (short *)0x0) && (local_40c != DAT_1001e998)) && (*local_40c == 0x5a4d))
           && (((iVar4 = *(int *)(local_40c + 0x1e), uVar5 = local_410,
                *(int *)(iVar4 + (int)local_40c) == 0x4550 &&
                (iVar2 = *(int *)(iVar4 + 0x80 + (int)local_40c), iVar2 != 0)) &&
               (*(int *)(iVar4 + 0x84 + (int)local_40c) != 0)))) {
          iVar4 = *(int *)(iVar2 + 0xc + (int)local_40c);
          local_418 = (int *)(iVar2 + (int)local_40c);
          while (local_410 = uVar5, iVar4 != 0) {
            pcVar13 = "KERNEL32.dll";
            local_414 = (char *)(local_418[3] + (int)local_40c);
            pcVar11 = local_414;
            pcVar12 = local_414;
            if (*local_414 == '\0') {
LAB_100016ea:
              if (*pcVar11 == '\0') goto LAB_100016ef;
LAB_100016f4:
              pcVar11 = "USER32.dll";
              if (*local_414 == '\0') {
LAB_1000172d:
                if (*pcVar12 == '\0') goto LAB_10001736;
              }
              else {
LAB_10001700:
                do {
                  cVar8 = *pcVar11;
                  if (cVar8 == '\0') goto LAB_1000172d;
                  cVar9 = *pcVar12;
                  pcVar11 = pcVar11 + 1;
                  pcVar12 = pcVar12 + 1;
                  if ((byte)(cVar9 + 0xbfU) < 0x1a) {
                    cVar9 = cVar9 + ' ';
                  }
                  if ((byte)(cVar8 + 0xbfU) < 0x1a) {
                    cVar8 = cVar8 + ' ';
                  }
                  if (cVar9 != cVar8) goto LAB_100017e3;
                } while (*pcVar12 != '\0');
LAB_10001736:
                if (*pcVar11 == '\0') goto LAB_1000173f;
              }
            }
            else {
              do {
                cVar8 = *pcVar13;
                if (cVar8 == '\0') goto LAB_100016ea;
                cVar9 = *pcVar11;
                pcVar13 = pcVar13 + 1;
                pcVar11 = pcVar11 + 1;
                if ((byte)(cVar9 + 0xbfU) < 0x1a) {
                  cVar9 = cVar9 + ' ';
                }
                if ((byte)(cVar8 + 0xbfU) < 0x1a) {
                  cVar8 = cVar8 + ' ';
                }
                if (cVar9 != cVar8) {
                  pcVar11 = "USER32.dll";
                  goto LAB_10001700;
                }
              } while (*pcVar11 != '\0');
LAB_100016ef:
              if (*pcVar13 != '\0') goto LAB_100016f4;
LAB_1000173f:
              if ((*local_418 != 0) && (local_418[4] != 0)) {
                piVar14 = (int *)(*local_418 + (int)local_40c);
                lpAddress = (int *)(local_418[4] + (int)local_40c);
                iVar4 = *piVar14;
                psVar10 = local_40c;
                while (iVar4 != 0) {
                  if (((-1 < iVar4) &&
                      (puVar6 = FUN_100019f0(local_414,(char *)((int)psVar10 + *piVar14 + 2)),
                      psVar10 = local_40c, puVar6 != (undefined *)0x0)) &&
                     ((undefined *)*lpAddress != puVar6)) {
                    local_420 = 0;
                    BVar7 = VirtualProtect(lpAddress,4,4,&local_420);
                    psVar10 = local_40c;
                    if (BVar7 != 0) {
                      *lpAddress = (int)puVar6;
                      local_428 = 0;
                      VirtualProtect(lpAddress,4,local_420,&local_428);
                      psVar10 = local_40c;
                    }
                  }
                  piVar1 = piVar14 + 1;
                  piVar14 = piVar14 + 1;
                  lpAddress = lpAddress + 1;
                  iVar4 = *piVar1;
                }
              }
            }
LAB_100017e3:
            iVar4 = local_418[8];
            local_418 = local_418 + 5;
            uVar5 = local_410;
          }
        }
        local_424 = local_424 + 1;
      } while (local_424 < uVar5);
    }
  }
  return;
}


/* Ghidra pseudocode, not original source. Address: 10002ca7 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* Library Function - Single Match
    __setmbcp_lk
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __setmbcp_lk(UINT param_1)

{
  BYTE *pBVar1;
  byte *pbVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  BOOL BVar6;
  BYTE *pBVar7;
  int iVar8;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined4 *puVar12;
  uint local_20;
  _cpinfo local_1c;
  undefined4 local_8;
  
  local_8 = DAT_10008550;
  if (param_1 != 0) {
    iVar9 = 0;
    uVar5 = 0;
    do {
      if (*(UINT *)((int)&DAT_10008450 + uVar5) == param_1) {
        puVar12 = &DAT_10008de0;
        for (iVar8 = 0x40; iVar8 != 0; iVar8 = iVar8 + -1) {
          *puVar12 = 0;
          puVar12 = puVar12 + 1;
        }
        local_20 = 0;
        *(undefined1 *)puVar12 = 0;
        pbVar10 = (byte *)(iVar9 * 0x30 + 0x10008460);
        do {
          bVar4 = *pbVar10;
          pbVar11 = pbVar10;
          while ((bVar4 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
            uVar5 = (uint)bVar4;
            if (uVar5 <= bVar3) {
              bVar4 = (&DAT_10008448)[local_20];
              do {
                pbVar2 = (byte *)((int)&DAT_10008de0 + uVar5 + 1);
                *pbVar2 = *pbVar2 | bVar4;
                uVar5 = uVar5 + 1;
              } while (uVar5 <= bVar3);
            }
            pbVar11 = pbVar11 + 2;
            bVar4 = *pbVar11;
          }
          local_20 = local_20 + 1;
          pbVar10 = pbVar10 + 8;
        } while (local_20 < 4);
        DAT_10008ee4 = param_1;
        DAT_10008dd4 = 1;
        DAT_10008dcc = _CPtoLCID();
        DAT_10008ef0 = *(undefined4 *)(&DAT_10008454 + extraout_ECX);
        DAT_10008ef4 = *(undefined4 *)(&DAT_10008458 + extraout_ECX);
        DAT_10008ef8 = *(undefined4 *)(&DAT_1000845c + extraout_ECX);
        goto LAB_10002e1e;
      }
      uVar5 = uVar5 + 0x30;
      iVar9 = iVar9 + 1;
    } while (uVar5 < 0xf0);
    BVar6 = GetCPInfo(param_1,&local_1c);
    if (BVar6 == 1) {
      puVar12 = &DAT_10008de0;
      for (iVar9 = 0x40; iVar9 != 0; iVar9 = iVar9 + -1) {
        *puVar12 = 0;
        puVar12 = puVar12 + 1;
      }
      *(undefined1 *)puVar12 = 0;
      DAT_10008ee4 = param_1;
      DAT_10008dcc = 0;
      if (local_1c.MaxCharSize < 2) {
        DAT_10008dd4 = 0;
      }
      else {
        if (local_1c.LeadByte[0] != '\0') {
          pBVar7 = local_1c.LeadByte + 1;
          do {
            bVar4 = *pBVar7;
            if (bVar4 == 0) break;
            for (uVar5 = (uint)pBVar7[-1]; uVar5 <= bVar4; uVar5 = uVar5 + 1) {
              pbVar10 = (byte *)((int)&DAT_10008de0 + uVar5 + 1);
              *pbVar10 = *pbVar10 | 4;
            }
            pBVar1 = pBVar7 + 1;
            pBVar7 = pBVar7 + 2;
          } while (*pBVar1 != 0);
        }
        uVar5 = 1;
        do {
          pbVar10 = (byte *)((int)&DAT_10008de0 + uVar5 + 1);
          *pbVar10 = *pbVar10 | 8;
          uVar5 = uVar5 + 1;
        } while (uVar5 < 0xff);
        DAT_10008dcc = _CPtoLCID();
        DAT_10008dd4 = extraout_ECX_00;
      }
      DAT_10008ef0 = 0;
      DAT_10008ef4 = 0;
      DAT_10008ef8 = 0;
      goto LAB_10002e1e;
    }
    if (DAT_10008be4 == 0) {
      return 0xffffffff;
    }
  }
  setSBCS();
LAB_10002e1e:
  setSBUpLow();
  return 0;
}


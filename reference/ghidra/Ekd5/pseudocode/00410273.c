/* Ghidra pseudocode, not original source. Address: 00410273 */

undefined4 __thiscall FUN_00410273(void *this,void *param_1)

{
  short sVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  short *pData;
  HCONV hConv;
  HSZ hszItem;
  UINT wFmt;
  UINT wType;
  DWORD dwTimeout;
  LPDWORD pdwResult;
  short *local_c;
  
  if (*(int *)((int)this + 0x20) != 0) {
    FUN_00481020(*(undefined **)((int)this + 0x20));
  }
  *(undefined4 *)((int)this + 0x34) = 0;
  iVar3 = _memcmp(param_1,&DAT_0048b348,4);
  if (iVar3 == 0) {
    if (*(byte *)((int)param_1 + 4) < 2) {
      if ((*(char *)((int)param_1 + 4) == '\x01') && (2 < *(byte *)((int)param_1 + 5))) {
        uVar4 = 0;
      }
      else {
        *(undefined4 *)((int)this + 0x30) = 6;
        if ((*(byte *)((int)param_1 + 4) < 2) && (*(char *)((int)param_1 + 5) == '\0')) {
          *(undefined4 *)((int)this + 0x30) = 0x10;
        }
        else {
          local_c = (short *)((int)param_1 + 6);
          bVar2 = false;
          while (!bVar2) {
            sVar1 = *local_c;
            pData = local_c + 2;
            local_c = (short *)((int)pData + (uint)(ushort)local_c[1]);
            if (sVar1 == 0) {
              bVar2 = true;
            }
            else if (sVar1 == 1) {
              if (DAT_00492f88 != (HCONV)0x0) {
                pdwResult = (LPDWORD)0x0;
                dwTimeout = 0xffffffff;
                wType = 0x4050;
                wFmt = 0;
                hszItem = (HSZ)0x0;
                hConv = DAT_00492f88;
                iVar3 = lstrlenA((LPCSTR)pData);
                DdeClientTransaction
                          ((LPBYTE)pData,iVar3 + 1,hConv,hszItem,wFmt,wType,dwTimeout,pdwResult);
              }
              *(undefined4 *)((int)this + 0x34) = 1;
            }
          }
          *(int *)((int)this + 0x30) = (int)local_c - (int)param_1;
        }
        *(void **)((int)this + 0x20) = param_1;
        iVar3 = FUN_0040fb50((int)this);
        *(int *)((int)this + 0xc) = *(int *)((int)this + 0x20) + iVar3 + *(int *)((int)this + 8);
        *(undefined4 *)((int)this + 0x28) = 1;
        uVar4 = 1;
      }
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}


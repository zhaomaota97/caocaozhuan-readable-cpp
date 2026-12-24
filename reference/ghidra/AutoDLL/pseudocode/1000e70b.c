/* Ghidra pseudocode, not original source. Address: 1000e70b */


/* WARNING: Function: __alloca_probe_16 replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

BOOL __cdecl
FUN_1000e70b(int *param_1,DWORD param_2,LPCSTR param_3,int param_4,LPWORD param_5,uint param_6,
            int param_7)

{
  uint uVar1;
  undefined4 *puVar2;
  int cchSrc;
  LPCWSTR lpSrcStr;
  BOOL BVar3;
  int local_20;
  int local_1c;
  char local_14;
  int local_10;
  uint local_c;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  FUN_10006170(&local_20,param_1);
  if (param_6 == 0) {
    param_6 = *(uint *)(local_1c + 8);
  }
  BVar3 = 0;
  uVar1 = 1;
  if (param_7 != 0) {
    uVar1 = 9;
  }
  local_10 = FUN_1000d3cb(param_6,uVar1,param_3,param_4,(LPWSTR)0x0,0);
  if (local_10 == 0) goto LAB_1000e7e5;
  local_c = local_10 * 2;
  uVar1 = -(uint)(local_c < local_c + 8) & local_c + 8;
  if (uVar1 == 0) {
    lpSrcStr = (LPCWSTR)0x0;
  }
  else if (uVar1 < 0x401) {
    puVar2 = (undefined4 *)&stack0xffffffd4;
    lpSrcStr = (LPCWSTR)&stack0xffffffd4;
    if (&stack0x00000000 != (undefined1 *)0x2c) {
LAB_1000e7a0:
      lpSrcStr = (LPCWSTR)(puVar2 + 2);
      if (lpSrcStr != (LPCWSTR)0x0) {
        _memset(lpSrcStr,0,local_c);
        cchSrc = FUN_1000d3cb(param_6,1,param_3,param_4,lpSrcStr,local_10);
        if (cchSrc != 0) {
          BVar3 = GetStringTypeW(param_2,lpSrcStr,cchSrc,param_5);
        }
      }
    }
  }
  else {
    puVar2 = FUN_1000a9c0(uVar1);
    lpSrcStr = (LPCWSTR)0x0;
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xdddd;
      goto LAB_1000e7a0;
    }
  }
  FUN_1000e809((int)lpSrcStr);
LAB_1000e7e5:
  if (local_14 != '\0') {
    *(uint *)(local_20 + 0x350) = *(uint *)(local_20 + 0x350) & 0xfffffffd;
  }
  return BVar3;
}


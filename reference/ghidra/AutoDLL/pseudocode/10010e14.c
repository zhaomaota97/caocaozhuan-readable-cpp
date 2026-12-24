/* Ghidra pseudocode, not original source. Address: 10010e14 */


/* WARNING: Function: __alloca_probe_16 replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int __cdecl
FUN_10010e14(int *param_1,ushort *param_2,uint param_3,char *param_4,int param_5,LPWSTR param_6,
            int param_7,uint param_8,int param_9)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  undefined4 *puVar5;
  void *this;
  void *this_00;
  LPCWSTR pWVar6;
  LPCWSTR pWVar7;
  
  iVar3 = param_5;
  if (0 < param_5) {
    iVar1 = FUN_10012b60(param_4,param_5);
    iVar3 = iVar1 + 1;
    if (param_5 <= iVar1) {
      iVar3 = iVar1;
    }
  }
  if (param_8 == 0) {
    param_8 = *(uint *)(*param_1 + 8);
  }
  uVar2 = 1;
  if (param_9 != 0) {
    uVar2 = 9;
  }
  iVar1 = FUN_1000d3cb(param_8,uVar2,param_4,iVar3,(LPWSTR)0x0,0);
  if (iVar1 == 0) {
    return 0;
  }
  uVar2 = iVar1 * 2 + 8;
  uVar2 = -(uint)((uint)(iVar1 * 2) < uVar2) & uVar2;
  if (uVar2 == 0) {
    pWVar6 = (LPCWSTR)0x0;
  }
  else if (uVar2 < 0x401) {
    puVar5 = (undefined4 *)&stack0xffffffe8;
    pWVar6 = (LPCWSTR)&stack0xffffffe8;
    if (&stack0x00000000 != (undefined1 *)0x18) {
LAB_10010ec5:
      pWVar6 = (LPCWSTR)(puVar5 + 2);
      if (((pWVar6 != (LPCWSTR)0x0) &&
          (iVar3 = FUN_1000d3cb(param_8,1,param_4,iVar3,pWVar6,iVar1), iVar3 != 0)) &&
         (iVar3 = FID_conflict____acrt_CompareStringEx_36
                            (this,param_2,param_3,pWVar6,iVar1,(LPWSTR)0x0,0,0,0,0), iVar3 != 0)) {
        if ((param_3 & 0x400) == 0) {
          this_00 = (void *)(iVar3 * 2 + 8);
          pvVar4 = (void *)(-(uint)((void *)(iVar3 * 2) < this_00) & (uint)this_00);
          if (pvVar4 == (void *)0x0) {
            pWVar7 = (LPCWSTR)0x0;
          }
          else if (pvVar4 < (void *)0x401) {
            puVar5 = (undefined4 *)&stack0xffffffe8;
            pWVar7 = (LPCWSTR)&stack0xffffffe8;
            if (&stack0x00000000 != (undefined1 *)0x18) {
LAB_10010f86:
              pWVar7 = (LPCWSTR)(puVar5 + 2);
              if ((pWVar7 != (LPCWSTR)0x0) &&
                 (iVar1 = FID_conflict____acrt_CompareStringEx_36
                                    (this_00,param_2,param_3,pWVar6,iVar1,pWVar7,iVar3,0,0,0),
                 iVar1 != 0)) {
                if (param_7 == 0) {
                  param_7 = 0;
                  param_6 = (LPWSTR)0x0;
                }
                iVar3 = FUN_1000d485(param_8,0,pWVar7,iVar3,(LPSTR)param_6,param_7,(LPCSTR)0x0,
                                     (LPBOOL)0x0);
                if (iVar3 != 0) {
                  FUN_1000e809((int)pWVar7);
                  goto LAB_10010fe6;
                }
              }
            }
          }
          else {
            this_00 = pvVar4;
            puVar5 = FUN_1000a9c0((SIZE_T)pvVar4);
            pWVar7 = (LPCWSTR)0x0;
            if (puVar5 != (undefined4 *)0x0) {
              *puVar5 = 0xdddd;
              goto LAB_10010f86;
            }
          }
          FUN_1000e809((int)pWVar7);
        }
        else if ((param_7 == 0) ||
                ((iVar3 <= param_7 &&
                 (iVar3 = FID_conflict____acrt_CompareStringEx_36
                                    ((void *)0x0,param_2,param_3,pWVar6,iVar1,param_6,param_7,0,0,0)
                 , iVar3 != 0)))) goto LAB_10010fe6;
      }
    }
  }
  else {
    puVar5 = FUN_1000a9c0(uVar2);
    pWVar6 = (LPCWSTR)0x0;
    if (puVar5 != (undefined4 *)0x0) {
      *puVar5 = 0xdddd;
      goto LAB_10010ec5;
    }
  }
  iVar3 = 0;
LAB_10010fe6:
  FUN_1000e809((int)pWVar6);
  return iVar3;
}


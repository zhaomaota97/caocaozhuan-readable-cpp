/* Ghidra pseudocode, not original source. Address: 1000623a */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined2 **** __cdecl
FUN_1000623a(uint param_1,undefined4 param_2,undefined2 ****param_3,undefined2 ****param_4,
            int param_5,int *param_6,undefined4 param_7)

{
  undefined2 *****pppppuVar1;
  undefined2 ****local_474;
  undefined2 ****local_470;
  undefined2 ****local_46c;
  undefined4 local_468;
  undefined2 *****local_464;
  __uint64 local_460 [7];
  undefined1 local_424 [1044];
  undefined4 local_10;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  local_464 = (undefined2 *****)param_3;
  if ((param_5 == 0) || ((param_4 != (undefined2 ****)0x0 && (param_3 == (undefined2 ****)0x0)))) {
    *(undefined1 *)(param_6 + 7) = 1;
    param_6[6] = 0x16;
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,param_6);
    return (undefined2 ****)0xffffffff;
  }
  local_474 = param_3;
  local_470 = param_4;
  local_46c = (undefined2 ****)0x0;
  if (((param_1 & 2) != 0) || (local_468 = 0, param_3 == (undefined2 ****)0x0)) {
    local_468 = 1;
  }
  local_464 = &local_474;
  FUN_10007426(local_460,&local_464,param_1,param_2,param_5,param_6,param_7);
  local_10 = 0;
  local_464 = (undefined2 *****)FUN_100077b6(local_460);
  pppppuVar1 = local_464;
  if (param_3 == (undefined2 ****)0x0) goto LAB_100063a1;
  if ((param_1 & 1) == 0) {
    if ((param_1 & 2) == 0) {
      if (param_4 == (undefined2 ****)0x0) goto LAB_1000637a;
      if (local_46c == param_4) {
        *(undefined2 *)((int)param_3 + (int)param_4 * 2 + -2) = 0;
        pppppuVar1 = (undefined2 *****)0xfffffffe;
        goto LAB_100063a1;
      }
    }
    else {
      if (param_4 == (undefined2 ****)0x0) goto LAB_100063a1;
      if ((int)local_464 < 0) {
        *(undefined2 *)param_3 = 0;
        goto LAB_100063a1;
      }
      if (local_46c == param_4) {
        *(undefined2 *)((int)param_3 + (int)param_4 * 2 + -2) = 0;
        goto LAB_100063a1;
      }
    }
    *(undefined2 *)((int)param_3 + (int)local_46c * 2) = 0;
  }
  else {
    if ((param_4 != (undefined2 ****)0x0) || (local_464 == (undefined2 *****)0x0)) {
      if (local_46c != param_4) {
        *(undefined2 *)((int)param_3 + (int)local_46c * 2) = 0;
        goto LAB_100063a1;
      }
      if (((int)local_464 < 0) || (local_464 <= param_4)) goto LAB_100063a1;
    }
LAB_1000637a:
    pppppuVar1 = (undefined2 *****)0xffffffff;
  }
LAB_100063a1:
  FUN_1000753c((int)local_424);
  return (undefined2 ****)pppppuVar1;
}


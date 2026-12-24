/* Ghidra pseudocode, not original source. Address: 10010606 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* Library Function - Single Match
    ___acrt_lowio_ensure_fh_exists
   
   Library: Visual Studio 2019 Release */

undefined4 __cdecl ___acrt_lowio_ensure_fh_exists(uint param_1)

{
  __acrt_ptd *p_Var1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  void *local_14;
  
  if (param_1 < 0x2000) {
    uVar4 = 0;
    ___acrt_lock(7);
    iVar5 = 0;
    iVar3 = DAT_1001f660;
    while (iVar3 <= (int)param_1) {
      if ((&DAT_1001f460)[iVar5] == 0) {
        puVar2 = ___acrt_lowio_create_handle_array();
        (&DAT_1001f460)[iVar5] = puVar2;
        if (puVar2 == (undefined4 *)0x0) {
          uVar4 = 0xc;
          break;
        }
        iVar3 = DAT_1001f660 + 0x40;
        DAT_1001f660 = iVar3;
      }
      iVar5 = iVar5 + 1;
    }
    FUN_1001069b();
  }
  else {
    p_Var1 = FUN_1000a95b();
    uVar4 = 9;
    *(undefined4 *)p_Var1 = 9;
    FUN_1000a7dd();
  }
  ExceptionList = local_14;
  return uVar4;
}


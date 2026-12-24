/* Ghidra pseudocode, not original source. Address: 10009461 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl FUN_10009461(int param_1)

{
  int *piVar1;
  int iVar2;
  __acrt_ptd *p_Var3;
  int *piVar4;
  byte *pbVar5;
  uint local_10;
  int *local_c;
  uint local_8;
  
  if (param_1 == 0) {
    iVar2 = 0;
  }
  else if ((param_1 == 2) || (param_1 == 1)) {
    ___acrt_initialize_multibyte();
    ___acrt_GetModuleFileNameA((HMODULE)0x0,&DAT_1001f2f8,0x104);
    _DAT_1001f7e8 = &DAT_1001f2f8;
    if ((DAT_1001f7f8 == (byte *)0x0) || (pbVar5 = DAT_1001f7f8, *DAT_1001f7f8 == 0)) {
      pbVar5 = &DAT_1001f2f8;
    }
    local_8 = 0;
    local_10 = 0;
    FUN_1000959e(pbVar5,(undefined4 *)0x0,(byte *)0x0,(int *)&local_8,(int *)&local_10);
    piVar4 = ___acrt_allocate_buffer_for_argv(local_8,local_10,1);
    if (piVar4 == (int *)0x0) {
      p_Var3 = FUN_1000a95b();
      iVar2 = 0xc;
      *(undefined4 *)p_Var3 = 0xc;
    }
    else {
      FUN_1000959e(pbVar5,piVar4,(byte *)(piVar4 + local_8),(int *)&local_8,(int *)&local_10);
      if (param_1 != 1) {
        local_c = (int *)0x0;
        iVar2 = FUN_1000c8ac(piVar4,&local_c);
        piVar1 = local_c;
        if (iVar2 == 0) {
          _DAT_1001f7ec = 0;
          iVar2 = *local_c;
          while (iVar2 != 0) {
            local_c = local_c + 1;
            _DAT_1001f7ec = _DAT_1001f7ec + 1;
            iVar2 = *local_c;
          }
          local_c = (int *)0x0;
          _DAT_1001f7f0 = piVar1;
          FUN_1000a970((LPVOID)0x0);
          iVar2 = 0;
        }
        else {
          FUN_1000a970(local_c);
        }
        local_c = (int *)0x0;
        FUN_1000a970(piVar4);
        return iVar2;
      }
      _DAT_1001f7ec = local_8 - 1;
      iVar2 = 0;
      _DAT_1001f7f0 = piVar4;
    }
    FUN_1000a970((LPVOID)0x0);
  }
  else {
    p_Var3 = FUN_1000a95b();
    iVar2 = 0x16;
    *(undefined4 *)p_Var3 = 0x16;
    FUN_1000a7dd();
  }
  return iVar2;
}


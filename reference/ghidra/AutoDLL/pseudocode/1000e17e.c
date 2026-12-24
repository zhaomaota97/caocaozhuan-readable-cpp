/* Ghidra pseudocode, not original source. Address: 1000e17e */


void __cdecl FUN_1000e17e(LPVOID param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int local_8;
  
  if ((((*(undefined ***)((int)param_1 + 0x88) != (undefined **)0x0) &&
       (*(undefined ***)((int)param_1 + 0x88) != &PTR_DAT_1001e780)) &&
      (*(int **)((int)param_1 + 0x7c) != (int *)0x0)) && (**(int **)((int)param_1 + 0x7c) == 0)) {
    piVar1 = *(int **)((int)param_1 + 0x84);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0)) {
      FUN_1000a970(piVar1);
      FID_conflict____acrt_locale_free_monetary(*(int *)((int)param_1 + 0x88));
    }
    piVar1 = *(int **)((int)param_1 + 0x80);
    if ((piVar1 != (int *)0x0) && (*piVar1 == 0)) {
      FUN_1000a970(piVar1);
      FID_conflict____free_lconv_num(*(undefined4 **)((int)param_1 + 0x88));
    }
    FUN_1000a970(*(LPVOID *)((int)param_1 + 0x7c));
    FUN_1000a970(*(LPVOID *)((int)param_1 + 0x88));
  }
  if ((*(int **)((int)param_1 + 0x8c) != (int *)0x0) && (**(int **)((int)param_1 + 0x8c) == 0)) {
    FUN_1000a970((LPVOID)(*(int *)((int)param_1 + 0x90) + -0xfe));
    FUN_1000a970((LPVOID)(*(int *)((int)param_1 + 0x94) + -0x80));
    FUN_1000a970((LPVOID)(*(int *)((int)param_1 + 0x98) + -0x80));
    FUN_1000a970(*(LPVOID *)((int)param_1 + 0x8c));
  }
  ___acrt_locale_free_lc_time_if_unreferenced(*(undefined ***)((int)param_1 + 0x9c));
  puVar2 = (undefined4 *)((int)param_1 + 0xa0);
  local_8 = 6;
  puVar3 = (undefined4 *)((int)param_1 + 0x28);
  do {
    if ((((undefined *)puVar3[-2] != &DAT_1001e198) &&
        (piVar1 = (int *)*puVar3, piVar1 != (int *)0x0)) && (*piVar1 == 0)) {
      FUN_1000a970(piVar1);
      FUN_1000a970((LPVOID)*puVar2);
    }
    if (((puVar3[-3] != 0) && (piVar1 = (int *)puVar3[-1], piVar1 != (int *)0x0)) && (*piVar1 == 0))
    {
      FUN_1000a970(piVar1);
    }
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 4;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  FUN_1000a970(param_1);
  return;
}


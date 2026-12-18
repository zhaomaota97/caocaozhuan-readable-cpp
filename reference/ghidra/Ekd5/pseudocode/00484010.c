/* Ghidra pseudocode, not original source. Address: 00484010 */

void __cdecl FUN_00484010(undefined **param_1)

{
  VirtualFree(param_1[4],0,0x8000);
  if ((undefined **)PTR_LOOP_00491588 == param_1) {
    PTR_LOOP_00491588 = param_1[1];
  }
  if (param_1 != &PTR_LOOP_0048f568) {
    *(undefined **)param_1[1] = *param_1;
    *(undefined **)(*param_1 + 4) = param_1[1];
    HeapFree(DAT_004bd764,0,param_1);
    return;
  }
  DAT_0048f578 = 0xffffffff;
  return;
}


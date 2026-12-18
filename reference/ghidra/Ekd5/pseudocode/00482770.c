/* Ghidra pseudocode, not original source. Address: 00482770 */

void FUN_00482770(void)

{
  void *pvStack_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_00487800;
  puStack_10 = &LAB_00482c08;
  pvStack_14 = ExceptionList;
  ExceptionList = &pvStack_14;
  if (DAT_004bccb0 != (code *)0x0) {
    local_8 = 1;
    ExceptionList = &pvStack_14;
    (*DAT_004bccb0)();
  }
  local_8 = 0xffffffff;
                    /* WARNING: Subroutine does not return */
  _abort();
}


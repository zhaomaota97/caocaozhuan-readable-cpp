/* Ghidra pseudocode, not original source. Address: 00481980 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 1998 Release */

void __cdecl __amsg_exit(int param_1)

{
  if (DAT_004bcca0 == 1) {
    FUN_00483c00();
  }
  FUN_00483c40((undefined *)param_1);
  (*(code *)PTR___exit_0048f320)(0xff);
  return;
}


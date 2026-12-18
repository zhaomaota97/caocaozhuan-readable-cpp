/* Ghidra pseudocode, not original source. Address: 00483e80 */

/* Library Function - Single Match
    _abort
   
   Library: Visual Studio 1998 Release */

void __cdecl _abort(void)

{
  FUN_00483c40((undefined *)0xa);
  FUN_00484c60(0x16);
                    /* WARNING: Subroutine does not return */
  __exit(3);
}


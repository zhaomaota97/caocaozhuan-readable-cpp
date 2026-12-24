/* Ghidra pseudocode, not original source. Address: 10002134 */


/* Library Function - Single Match
    __heap_term
   
   Library: Visual Studio 2003 Release */

void __cdecl __heap_term(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_10009004 == 3) {
    iVar1 = 0;
    if (0 < DAT_10008db4) {
      puVar2 = (undefined4 *)((int)DAT_10008db8 + 0xc);
      do {
        VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
        VirtualFree((LPVOID)*puVar2,0,0x8000);
        HeapFree(DAT_10009000,0,(LPVOID)puVar2[1]);
        puVar2 = puVar2 + 5;
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_10008db4);
    }
    HeapFree(DAT_10009000,0,DAT_10008db8);
  }
  HeapDestroy(DAT_10009000);
  return;
}


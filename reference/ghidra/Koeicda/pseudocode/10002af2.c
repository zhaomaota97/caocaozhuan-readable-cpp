/* Ghidra pseudocode, not original source. Address: 10002af2 */


/* Library Function - Single Match
    _setSBCS
   
   Library: Visual Studio 2003 Release */

void __cdecl setSBCS(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10008de0;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_10008ee4 = 0;
  DAT_10008dd4 = 0;
  DAT_10008dcc = 0;
  DAT_10008ef0 = 0;
  DAT_10008ef4 = 0;
  DAT_10008ef8 = 0;
  return;
}


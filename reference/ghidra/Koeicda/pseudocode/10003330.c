/* Ghidra pseudocode, not original source. Address: 10003330 */


/* Library Function - Single Match
    ___sbh_alloc_new_region
   
   Library: Visual Studio 2003 Release */

undefined4 * ___sbh_alloc_new_region(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_10008db4 == DAT_10008dc4) {
    pvVar2 = HeapReAlloc(DAT_10009000,0,DAT_10008db8,(DAT_10008dc4 * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_10008dc4 = DAT_10008dc4 + 0x10;
    DAT_10008db8 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_10008db8 + DAT_10008db4 * 0x14);
  pvVar2 = HeapAlloc(DAT_10009000,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_10008db4 = DAT_10008db4 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_10009000,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}


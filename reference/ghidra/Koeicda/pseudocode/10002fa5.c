/* Ghidra pseudocode, not original source. Address: 10002fa5 */


/* Library Function - Single Match
    ___sbh_heap_init
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl ___sbh_heap_init(undefined4 param_1)

{
  DAT_10008db8 = HeapAlloc(DAT_10009000,0,0x140);
  if (DAT_10008db8 == (LPVOID)0x0) {
    return 0;
  }
  DAT_10008db0 = 0;
  DAT_10008db4 = 0;
  DAT_10008dc0 = DAT_10008db8;
  DAT_10008dbc = param_1;
  DAT_10008dc4 = 0x10;
  return 1;
}


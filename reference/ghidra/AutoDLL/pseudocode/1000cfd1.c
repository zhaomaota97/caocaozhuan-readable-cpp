/* Ghidra pseudocode, not original source. Address: 1000cfd1 */


/* Library Function - Single Match
    ___acrt_initialize_multibyte
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 ___acrt_initialize_multibyte(void)

{
  int in_EAX;
  int iVar1;
  
  if (DAT_1001f7e4 == '\0') {
    DAT_1001f7dc = &DAT_1001e258;
    DAT_1001f7d8 = &DAT_1001e580;
    DAT_1001f7d4 = &DAT_1001e478;
    iVar1 = FUN_1000a2f4();
    in_EAX = FUN_1000cddc(-3,'\x01',iVar1,&DAT_1001f7dc);
    DAT_1001f7e4 = '\x01';
  }
  return CONCAT31((int3)((uint)in_EAX >> 8),1);
}


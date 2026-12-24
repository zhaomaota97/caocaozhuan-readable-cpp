/* Ghidra pseudocode, not original source. Address: 10006140 */


/* Library Function - Single Match
    __NLG_Notify
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2017 Release, Visual Studio 2019 Debug, Visual
   Studio 2019 Release */

void __NLG_Notify(ulong param_1)

{
  undefined4 in_EAX;
  undefined4 unaff_EBP;
  
  DAT_1001e0b8 = param_1;
  DAT_1001e0b4 = in_EAX;
  DAT_1001e0bc = unaff_EBP;
  return;
}


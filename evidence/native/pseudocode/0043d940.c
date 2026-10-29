// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043d940

undefined4 FUN_0043d940(int param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  
  puVar2 = (uint *)(param_1 * 0x200 + DAT_00635744);
  uVar1 = *puVar2;
  *puVar2 = (param_2 == 0 ^ uVar1) & 1 ^ uVar1;
  return 1;
}



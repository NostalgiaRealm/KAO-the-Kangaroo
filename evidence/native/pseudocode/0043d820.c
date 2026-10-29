// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043d820

bool FUN_0043d820(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x200 + DAT_00635744;
  if (param_2 < 0) {
    param_2 = param_2 + *(int *)(*(int *)(iVar1 + 0xfc) + 0x38 + *(int *)(iVar1 + 0x104) * 0x7c);
  }
  return *(int *)(iVar1 + 0x100) == param_2;
}



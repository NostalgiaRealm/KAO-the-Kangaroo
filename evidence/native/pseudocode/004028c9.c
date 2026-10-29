// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004028c9

int thunk_FUN_004aec70(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    iVar1 = *param_1;
    param_1 = param_1 + 1;
    iVar2 = iVar2 + iVar1;
  }
  return iVar2;
}



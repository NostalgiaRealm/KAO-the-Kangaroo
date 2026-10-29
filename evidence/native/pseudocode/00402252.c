// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402252

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041efe0(int param_1)

{
  char cVar1;
  float fVar2;
  float fVar3;
  undefined4 uVar4;
  undefined1 auStack_48 [56];
  float fStack_10;
  
  cVar1 = *(char *)(param_1 + 0x60);
  if ((cVar1 != '\'') && (cVar1 != '(')) {
    if (cVar1 == ')') goto LAB_0041f059;
    if (cVar1 != '0') {
      thunk_FUN_00407880(auStack_48,param_1 + 8);
      thunk_FUN_00408660(param_1,0);
      fStack_10 = *(float *)(param_1 + 0x17c) - (float)_DAT_004c74e0;
      thunk_FUN_0043bdb0(DAT_004cf1b4,auStack_48);
      thunk_FUN_0043c5d0(DAT_004cf1b4,1);
      *(undefined4 *)(param_1 + 0x118) = 0x14;
      return;
    }
  }
  if (cVar1 != ')') {
    thunk_FUN_0043c5d0(DAT_004cf1b4,0);
    *(undefined4 *)(param_1 + 0x118) = 0;
    return;
  }
LAB_0041f059:
  fVar2 = *(float *)(param_1 + 0xd4);
  thunk_FUN_00407880(auStack_48,param_1 + 8);
  thunk_FUN_00408660(param_1,0);
  fVar3 = (float)_DAT_004c71b0 / fVar2;
  if (fVar3 <= (float)*(int *)(param_1 + 0x24c)) {
    fStack_10 = *(float *)(param_1 + 0x17c) - (float)_DAT_004c74e0;
  }
  else {
    fStack_10 = (*(float *)(param_1 + 0x17c) - (float)_DAT_004c74d0) +
                fVar2 * (float)*(int *)(param_1 + 0x24c) * (float)_DAT_004c7108;
  }
  thunk_FUN_0043bdb0(DAT_004cf1b4,auStack_48);
  thunk_FUN_0043c5d0(DAT_004cf1b4,1);
  if ((float)*(int *)(param_1 + 0x24c) < fVar3) {
    uVar4 = __ftol();
    thunk_FUN_0043be20(DAT_004cf1b4,uVar4);
    *(undefined4 *)(param_1 + 0x118) = 0;
    return;
  }
  thunk_FUN_0043be20(DAT_004cf1b4,0xff);
  *(undefined4 *)(param_1 + 0x118) = 0;
  return;
}



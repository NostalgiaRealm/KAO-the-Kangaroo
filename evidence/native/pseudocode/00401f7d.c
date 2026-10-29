// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401f7d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00420cb0(int param_1)

{
  undefined4 uVar1;
  float10 fVar2;
  
  thunk_FUN_004078f0(&DAT_00578d24,param_1 + 8,*(undefined4 *)(param_1 + 0x24));
  fVar2 = (float10)FUN_004b314a();
  FUN_004b314a();
  thunk_FUN_00407250(*(undefined4 *)(param_1 + 0x24),(float)fVar2);
  fVar2 = (float10)FUN_004b314a();
  *(float *)(param_1 + 0x24) = (float)fVar2;
  uVar1 = thunk_FUN_004071e0((float)fVar2);
  *(undefined4 *)(param_1 + 0x18) = uVar1;
  *(undefined4 *)(param_1 + 0x118) = 0;
  if (*(int *)(param_1 + 0x34) == *(int *)(param_1 + 0x38) + -1) {
    *(undefined1 *)(param_1 + 0x60) = 1;
    thunk_FUN_004083b0(param_1,0,0);
    *(undefined4 *)(param_1 + 0x58) = 600;
    DAT_0052386c = 0x3f800000;
    if ((DAT_004d2d48 == 1) || (DAT_004d2d48 == 2)) {
      uVar1 = 0x14;
    }
    else if (DAT_004d2d48 == 4) {
      uVar1 = 0x19;
    }
    else {
      uVar1 = 100;
    }
    *(undefined4 *)(param_1 + 0x118) = uVar1;
    *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) | 1;
  }
  return;
}



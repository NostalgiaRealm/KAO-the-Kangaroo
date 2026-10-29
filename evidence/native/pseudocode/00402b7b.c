// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b7b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a2190(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined1 *puVar5;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uVar4 = 0;
  puVar5 = (undefined1 *)(param_1 + 0x15);
  do {
    uVar1 = __ftol();
    puVar5[1] = uVar1;
    *puVar5 = uVar1;
    puVar5[-1] = uVar1;
    puVar5[2] = 0xfe;
    if (*(int *)(param_1 + 0xcc) == 0) {
      if ((uVar4 == 1) || (uVar4 == 2)) {
        iVar2 = 1;
      }
      else {
        iVar2 = 0;
      }
      fStack_c = ((float)(iVar2 << 8) - (float)_DAT_004c71b0) * (float)_DAT_004c77b0 *
                 *(float *)(param_1 + 0xc4) * *(float *)(param_1 + 0xc0);
      fStack_8 = (*(float *)(param_1 + 0xb8) - (float)((uint)(1 < uVar4) << 7)) *
                 (float)(double)s_3333333__004c7e48._0_8_ * *(float *)(param_1 + 200) *
                 *(float *)(param_1 + 0xc0);
      fStack_4 = (float)_DAT_004c7e38 - (float)(1 < uVar4) * (float)_DAT_004c72b0;
    }
    else {
      if ((uVar4 == 1) || (uVar4 == 2)) {
        iVar2 = 1;
      }
      else {
        iVar2 = 0;
      }
      fStack_c = ((float)(iVar2 << 8) - (float)_DAT_004c71b0) * (float)_DAT_004c77b0 *
                 *(float *)(param_1 + 0xc4) * *(float *)(param_1 + 0xc0);
      fStack_8 = *(float *)(param_1 + 0xb8) - (float)(1 < uVar4) * (float)_DAT_004c72a0;
      fStack_4 = *(float *)(param_1 + 200) * *(float *)(param_1 + 0xc0) * (float)(1 < uVar4) *
                 (float)_DAT_004c71b0 - (float)_DAT_004c7500;
    }
    uVar3 = __ftol();
    thunk_FUN_00466840(&fStack_c,&fStack_c,uVar3);
    *(float *)(puVar5 + -0xd) = fStack_4;
    *(float *)(puVar5 + -0x15) = fStack_c;
    *(float *)(puVar5 + -0x11) = fStack_8;
    uVar4 = uVar4 + 1;
    puVar5 = puVar5 + 0x20;
  } while (uVar4 < 4);
  *(undefined4 *)(param_1 + 0x80) = 0;
  *(undefined4 *)(param_1 + 0x84) = 1;
  *(undefined4 *)(param_1 + 0x88) = 2;
  *(undefined4 *)(param_1 + 0x8c) = 3;
  *(undefined4 *)(param_1 + 0x90) = 0;
  *(undefined4 *)(param_1 + 0xa0) = 0;
  *(undefined4 *)(param_1 + 0x94) = 0x437f0000;
  *(undefined4 *)(param_1 + 0xa4) = 0;
  *(undefined4 *)(param_1 + 0x98) = 0x437f0000;
  *(undefined4 *)(param_1 + 0xa8) = 0x437f0000;
  *(undefined4 *)(param_1 + 0x9c) = 0x437f0000;
  *(undefined4 *)(param_1 + 0xac) = 0;
  return;
}



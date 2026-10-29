/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a2190 FUN_004a2190
 * Signature and identifiers may be inferred. Body: 004a2190-004a2381
 * Decompiler message: 
 */

void FUN_004a2190(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined1 *puVar5;
  float local_c;
  float local_8;
  float local_4;
  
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
      local_c = ((float)(iVar2 << 8) - 128.0) * 0.8 * *(float *)(param_1 + 0xc4) *
                *(float *)(param_1 + 0xc0);
      local_8 = (*(float *)(param_1 + 0xb8) - (float)((uint)(1 < uVar4) << 7)) * 19.2 *
                *(float *)(param_1 + 200) * *(float *)(param_1 + 0xc0);
      local_4 = -576.0 - (float)(1 < uVar4) * 32.0;
    }
    else {
      if ((uVar4 == 1) || (uVar4 == 2)) {
        iVar2 = 1;
      }
      else {
        iVar2 = 0;
      }
      local_c = ((float)(iVar2 << 8) - 128.0) * 0.8 * *(float *)(param_1 + 0xc4) *
                *(float *)(param_1 + 0xc0);
      local_8 = *(float *)(param_1 + 0xb8) - (float)(1 < uVar4) * 64.0;
      local_4 = *(float *)(param_1 + 200) * *(float *)(param_1 + 0xc0) * (float)(1 < uVar4) * 128.0
                - 1024.0;
    }
    uVar3 = __ftol();
    thunk_FUN_00466840(&local_c,&local_c,uVar3);
    *(float *)(puVar5 + -0xd) = local_4;
    *(float *)(puVar5 + -0x15) = local_c;
    *(float *)(puVar5 + -0x11) = local_8;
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


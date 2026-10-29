/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00484c10 FUN_00484c10
 * Signature and identifiers may be inferred. Body: 00484c10-00484df4
 * Decompiler message: 
 */

void FUN_00484c10(uint *param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  float fVar8;
  uint local_28;
  
  puVar3 = param_1;
  param_1[0x22] = param_1[0x14] >> 1;
  local_28 = 0;
  if (*param_1 != 0) {
    param_1 = (uint *)0x0;
    do {
      uVar7 = puVar3[0x22];
      if ((int)uVar7 < 0x168) {
        uVar6 = 0xff;
        uVar5 = 0;
        fsin((float10)(int)uVar7 * (float10)0.004361111111111112);
        iVar4 = __ftol();
      }
      else if (720.0 <= (double)(int)uVar7) {
        uVar5 = 0xff;
        uVar6 = 0;
        iVar4 = 0xff;
        puVar3[0x22] = 0x2d0;
      }
      else {
        fsin((float10)((int)uVar7 % 0x168) * (float10)0.004361111111111112);
        uVar5 = __ftol();
        uVar6 = 0xff - uVar5;
        iVar4 = 0xff;
      }
      uVar7 = puVar3[8];
      uVar1 = puVar3[9];
      iVar2 = *(int *)(puVar3[5] + 0x54 + (int)param_1);
      fVar8 = (float)(int)puVar3[0x22] * 0.00034722223 + 1.0;
      *(uint *)(iVar2 + 4) = puVar3[7];
      *(uint *)(iVar2 + 8) = uVar7;
      *(uint *)(iVar2 + 0xc) = uVar1;
      *(float *)(iVar2 + 0x20) = fVar8;
      *(byte *)(iVar2 + 0x6d) = *(byte *)(iVar2 + 0x6d) & 0x87;
      *(undefined2 *)(iVar2 + 0x10) = 0;
      *(undefined2 *)(iVar2 + 0x12) = 0;
      *(undefined2 *)(iVar2 + 0x14) = 0;
      *(uint *)(*(int *)(puVar3[5] + 0x54 + (int)param_1) + 0x18) =
           (iVar4 << 8 | uVar5) << 0x10 | uVar6;
      thunk_FUN_00499f90(puVar3[0x26],puVar3 + 7);
      thunk_FUN_00499f20(puVar3[0x26],(float)(uVar5 * 4) * fVar8,0,(float)(uVar6 * 4) * fVar8);
      if (iVar4 == 0) {
        uVar7 = puVar3[0x26];
        fVar8 = 0.0;
      }
      else {
        uVar7 = puVar3[0x26];
        fVar8 = (float)(iVar4 + 0x80);
      }
      thunk_FUN_00499f60(uVar7,fVar8);
      local_28 = local_28 + 1;
      param_1 = (uint *)((int)param_1 + 0x60);
    } while (local_28 < *puVar3);
  }
  return;
}


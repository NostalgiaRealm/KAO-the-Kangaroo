/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048b200 reviewed_ilt_target_0048b200
 * Signature and identifiers may be inferred. Body: 0048b200-0048b49d
 * Decompiler message: 
 */

void reviewed_ilt_target_0048b200(int param_1)

{
  float fVar1;
  char cVar2;
  int iVar3;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined4 unaff_EBX;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 auStack_10c [4];
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  undefined4 uStack_f4;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  float *pfStack_bc;
  float *pfStack_b8;
  undefined4 *puStack_b4;
  undefined4 uStack_b0;
  float *pfStack_ac;
  float *pfStack_a8;
  float *pfStack_a4;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  uint uStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  undefined4 uStack_74;
  float fStack_70;
  undefined4 uStack_6c;
  undefined4 auStack_68 [13];
  undefined4 uStack_34;
  undefined4 uStack_20;
  
  *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
  *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 1;
  fStack_80 = *(float *)(param_1 + 0x28);
  fStack_7c = *(float *)(param_1 + 0x2c);
  fVar1 = *(float *)(param_1 + 0x34);
  fStack_78 = *(float *)(param_1 + 0x30);
  fStack_8c = *(float *)(param_1 + 0x38);
  fStack_88 = *(float *)(param_1 + 0x3c);
  fStack_90 = fVar1;
  if (*(int *)(param_1 + 100) != 0) {
    fStack_90 = fVar1 - fStack_80;
    pfStack_a8 = &fStack_90;
    pfStack_a4 = (float *)CONCAT22((short)((uint)fVar1 >> 0x10),*(short *)(param_1 + 0x50) << 8);
    pfStack_ac = &fStack_90;
    fStack_8c = fStack_8c - fStack_7c;
    fStack_88 = fStack_88 - fStack_78;
    uStack_b0 = 0x48b296;
    thunk_FUN_00466840();
    fStack_90 = fStack_80 + fStack_90;
    fStack_8c = fStack_7c + fStack_8c;
    fStack_88 = fStack_78 + fStack_88;
  }
  pfStack_a4 = &fStack_90;
  pfStack_a8 = &fStack_80;
  pfStack_ac = *(float **)(*(int *)(param_1 + 0x14) + 0x54);
  uStack_b0 = 0x48b2d3;
  thunk_FUN_0048abf0();
  if ((*(int *)(param_1 + 100) == 0) || ((*(byte *)(param_1 + 0x50) & 3) == 0)) {
    uStack_84 = *(uint *)(param_1 + 0x88) & 0x8000007f;
    if ((int)uStack_84 < 0) {
      uStack_84 = (uStack_84 - 1 | 0xffffff80) + 1;
    }
    pfStack_a4 = (float *)0x48b314;
    cVar2 = __ftol();
    uVar4 = CONCAT31((int3)((uint)unaff_EBX >> 8),-1 - cVar2);
    pfStack_a4 = (float *)0x48b31e;
    cVar2 = __ftol();
    pfStack_a4 = (float *)0x1;
    pfStack_a8 = (float *)0x0;
    pfStack_b8 = (float *)CONCAT31((int3)((uint)extraout_ECX >> 8),-1 - cVar2);
    uStack_b0 = 1;
    puStack_b4 = (undefined4 *)0xff;
    uStack_84 = CONCAT31(uStack_84._1_3_,-1 - cVar2);
    pfStack_bc = (float *)0x2;
    uStack_c0 = 0xff;
    uStack_d0 = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54);
    uStack_c8 = 0;
    uStack_cc = 0;
    uStack_d4 = 0x48b34c;
    uStack_c4 = uVar4;
    pfStack_ac = (float *)uVar4;
    thunk_FUN_004968c0();
    uStack_d4 = 1;
    uStack_d8 = 0;
    auStack_10c[3] = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54);
    uStack_e0 = 5;
    uStack_e4 = 0xff;
    uStack_e8 = uStack_84;
    uStack_ec = 6;
    uStack_f0 = 0xff;
    uStack_f8 = 4;
    uStack_fc = 2;
    auStack_10c[2] = 0x48b375;
    uStack_f4 = uVar4;
    uStack_dc = uVar4;
    thunk_FUN_004968c0();
    pfStack_a4 = (float *)0x1;
    pfStack_a8 = (float *)0x0;
    uStack_b0 = 1;
    puStack_b4 = (undefined4 *)0x0;
    pfStack_b8 = (float *)uStack_84;
    pfStack_bc = (float *)0x3;
    uStack_c0 = 0xff;
    uStack_c4 = uStack_84;
    uStack_c8 = 2;
    uStack_cc = 1;
    uStack_d0 = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54);
    uStack_d4 = 0x48b39e;
    pfStack_ac = (float *)uVar4;
    thunk_FUN_004968c0();
    uStack_d4 = 1;
    uStack_d8 = 0;
    uStack_e0 = 5;
    uStack_e4 = 0;
    uStack_e8 = uStack_84;
    uStack_ec = 7;
    uStack_f0 = 0xff;
    uStack_f4 = uStack_84;
    auStack_10c[3] = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x54);
    uStack_f8 = 6;
    uStack_fc = 3;
    auStack_10c[2] = 0x48b3c4;
    uStack_dc = uVar4;
    thunk_FUN_004968c0();
    iVar3 = *(int *)(*(int *)(param_1 + 0x14) + 0x54);
    *(byte *)(iVar3 + 0x21) = *(byte *)(iVar3 + 0x21) | 1;
    uStack_74 = DAT_00578d24;
    fStack_70 = DAT_00578d28 + 64.0;
    pfStack_a8 = &fStack_90;
    pfStack_a4 = (float *)0x42000000;
    pfStack_ac = &fStack_80;
    uStack_6c = DAT_00578d2c;
    uStack_b0 = 0x48b415;
    thunk_FUN_00474830();
    puStack_b4 = &uStack_74;
    uStack_b0 = 0x42000000;
    pfStack_b8 = &fStack_90;
    pfStack_bc = &fStack_80;
    uStack_c0 = 0x48b42e;
    iVar3 = thunk_FUN_004920f0();
    if ((iVar3 != 0) && (DAT_00566998 == 0)) {
      pfStack_ac = (float *)CONCAT22(extraout_var,DAT_00578d1c._2_2_);
      pfStack_a4 = (float *)0x0;
      pfStack_a8 = (float *)0x14;
      uStack_b0 = 0x48b44f;
      thunk_FUN_00463690();
      uStack_34 = 0x10;
      pfStack_a4 = (float *)0x0;
      uStack_20 = 0;
      DAT_005a95b0 = 0x18;
      puVar5 = auStack_68;
      puVar6 = auStack_10c;
      for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      thunk_FUN_00484330();
      DAT_00566998 = 0x104;
    }
    *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 1;
  }
  return;
}


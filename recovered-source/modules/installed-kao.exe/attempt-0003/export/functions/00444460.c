/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00444460 reviewed_ilt_target_00444460
 * Signature and identifiers may be inferred. Body: 00444460-004445ca
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_00444460
               (undefined4 *param_1,undefined4 param_2,undefined4 param_3,float param_4,
               float param_5,undefined4 param_6,float param_7)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined1 auStack_a0 [8];
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float afStack_80 [16];
  float fStack_40;
  float fStack_3c;
  float fStack_20;
  float fStack_1c;
  
  uStack_b0 = *param_1;
  uStack_ac = param_1[1];
  uStack_a8 = param_1[2];
  reviewed_ilt_target_00495120(auStack_a0,&uStack_b0,&DAT_0057d728,1);
  if (16.0 <= fStack_98) {
    pfVar3 = afStack_80 + 1;
    pfVar4 = (float *)&DAT_004d2a34;
    do {
      pfVar5 = pfVar4 + 2;
      pfVar3[-1] = fStack_90;
      *pfVar3 = fStack_8c;
      pfVar3[1] = fStack_98;
      pfVar3[2] = fStack_94;
      fVar1 = pfVar4[-1];
      pfVar3[6] = 0.0;
      pfVar3[3] = fVar1;
      pfVar3[4] = *pfVar4;
      pfVar3[5] = param_7;
      pfVar3 = pfVar3 + 8;
      pfVar4 = pfVar5;
    } while ((int)pfVar5 < 0x4d2a54);
    fVar1 = _DAT_005b45a0 * param_4 * 0.0016666667;
    fVar2 = _DAT_005b45a4 * param_5 * 0.0016666667;
    afStack_80[0] = afStack_80[0] + fVar1;
    afStack_80[8] = afStack_80[8] - fVar1;
    fStack_40 = fStack_40 - fVar1;
    fStack_20 = fStack_20 + fVar1;
    afStack_80[1] = afStack_80[1] - fVar2;
    afStack_80[9] = afStack_80[9] - fVar2;
    fStack_3c = fStack_3c + fVar2;
    fStack_1c = fStack_1c + fVar2;
    (*DAT_005ccda8)(3,param_6);
    thunk_FUN_00439550(afStack_80,4);
  }
  return;
}


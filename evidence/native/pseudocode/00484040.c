// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00484040

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00484040(uint *param_1)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  int iVar10;
  undefined4 uVar11;
  uint uVar12;
  int iVar13;
  float10 fVar14;
  float10 fVar15;
  float10 fVar16;
  uint uStack_8c;
  undefined1 auStack_88 [48];
  float fStack_58;
  float fStack_54;
  float fStack_50;
  undefined1 auStack_48 [72];
  
  uVar12 = param_1[0x22];
  param_1[0x22] = uVar12 + 1;
  if ((int)(uVar12 + 1) < 0x2e) {
    iVar13 = 0;
    uStack_8c = 0;
    if (*param_1 != 0) {
      do {
        fVar6 = DAT_00578d24 + *(float *)(iVar13 + param_1[5]);
        iVar10 = iVar13 + param_1[5];
        fVar7 = DAT_00578d28 + *(float *)(iVar10 + 4);
        fVar8 = DAT_00578d2c + *(float *)(iVar10 + 8);
        fVar14 = (float10)thunk_FUN_004991f0();
        fVar2 = (float10)_DAT_004c7030;
        fVar4 = (float10)_DAT_004c7190;
        fVar15 = (float10)thunk_FUN_004991f0();
        fVar3 = (float10)_DAT_004c7030;
        fVar5 = (float10)_DAT_004c7190;
        fVar16 = (float10)thunk_FUN_004991f0();
        fVar9 = (float)((fVar14 * fVar2 + (float10)fVar6) - fVar4) - fVar6;
        fVar1 = (float)(((fVar16 * (float10)_DAT_004c7030 + (float10)fVar8) - (float10)_DAT_004c7190
                        ) - (float10)fVar8);
        thunk_FUN_0042cad0(auStack_88);
        thunk_FUN_0042ce10(auStack_88,0x3e4ccccd);
        thunk_FUN_0042ce50(auStack_88,0x3e99999a);
        thunk_FUN_0042ce90(auStack_88,0x3e4ccccd);
        fpatan((float10)((float)((fVar15 * fVar3 + (float10)fVar7) - fVar5) - fVar7),
               SQRT((float10)fVar9 * (float10)fVar9 + (float10)fVar1 * (float10)fVar1));
        uVar11 = __ftol();
        thunk_FUN_0042d0c0(auStack_88,uVar11);
        fpatan((float10)fVar9,(float10)fVar1);
        uVar11 = __ftol();
        thunk_FUN_0042d230(auStack_88,uVar11);
        fStack_58 = fVar6;
        fStack_54 = fVar7;
        fStack_50 = fVar8;
        thunk_FUN_0042dc00(auStack_48,auStack_88);
        thunk_FUN_00496710(*(undefined4 *)(iVar13 + 0x54 + param_1[5]),auStack_48);
        if (param_1[0x19] == 1) {
          iVar10 = __ftol();
          uVar12 = iVar10 << 0x18 | 0x4040ff;
        }
        else {
          iVar10 = __ftol();
          uVar12 = iVar10 << 0x18 | 0xff4040;
        }
        *(uint *)(*(int *)(iVar13 + 0x54 + param_1[5]) + 0x18) = uVar12;
        uStack_8c = uStack_8c + 1;
        iVar13 = iVar13 + 0x60;
      } while (uStack_8c < *param_1);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}



/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e38 thunk_FUN_00484040
 * Signature and identifiers may be inferred. Body: 00401e38-00401e3c
 * Decompiler message: 
 */

void thunk_FUN_00484040(uint *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  uint uStack_8c;
  undefined1 auStack_88 [48];
  float fStack_58;
  float fStack_54;
  float fStack_50;
  undefined1 auStack_48 [72];
  
  uVar8 = param_1[0x22];
  param_1[0x22] = uVar8 + 1;
  if ((int)(uVar8 + 1) < 0x2e) {
    iVar9 = 0;
    uStack_8c = 0;
    if (*param_1 != 0) {
      do {
        fVar2 = DAT_00578d24 + *(float *)(iVar9 + param_1[5]);
        iVar6 = iVar9 + param_1[5];
        fVar3 = DAT_00578d28 + *(float *)(iVar6 + 4);
        fVar4 = DAT_00578d2c + *(float *)(iVar6 + 8);
        fVar10 = (float10)thunk_FUN_004991f0();
        fVar11 = (float10)thunk_FUN_004991f0();
        fVar12 = (float10)thunk_FUN_004991f0();
        fVar5 = (float)((fVar10 * (float10)100.0 + (float10)fVar2) - (float10)50.0) - fVar2;
        fVar1 = (float)(((fVar12 * (float10)100.0 + (float10)fVar4) - (float10)50.0) -
                       (float10)fVar4);
        thunk_FUN_0042cad0(auStack_88);
        thunk_FUN_0042ce10(auStack_88,0x3e4ccccd);
        thunk_FUN_0042ce50(auStack_88,0x3e99999a);
        thunk_FUN_0042ce90(auStack_88,0x3e4ccccd);
        fpatan((float10)((float)((fVar11 * (float10)100.0 + (float10)fVar3) - (float10)50.0) - fVar3
                        ),SQRT((float10)fVar5 * (float10)fVar5 + (float10)fVar1 * (float10)fVar1));
        uVar7 = __ftol();
        thunk_FUN_0042d0c0(auStack_88,uVar7);
        fpatan((float10)fVar5,(float10)fVar1);
        uVar7 = __ftol();
        thunk_FUN_0042d230(auStack_88,uVar7);
        fStack_58 = fVar2;
        fStack_54 = fVar3;
        fStack_50 = fVar4;
        thunk_FUN_0042dc00(auStack_48,auStack_88);
        thunk_FUN_00496710(*(undefined4 *)(iVar9 + 0x54 + param_1[5]),auStack_48);
        if (param_1[0x19] == 1) {
          iVar6 = __ftol();
          uVar8 = iVar6 << 0x18 | 0x4040ff;
        }
        else {
          iVar6 = __ftol();
          uVar8 = iVar6 << 0x18 | 0xff4040;
        }
        *(uint *)(*(int *)(iVar9 + 0x54 + param_1[5]) + 0x18) = uVar8;
        uStack_8c = uStack_8c + 1;
        iVar9 = iVar9 + 0x60;
      } while (uStack_8c < *param_1);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040171c thunk_FUN_0045d410
 * Signature and identifiers may be inferred. Body: 0040171c-00401720
 * Decompiler message: 
 */

undefined4 * thunk_FUN_0045d410(float *param_1,ushort param_2)

{
  float fVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  float10 fVar9;
  float10 extraout_ST0;
  float fStack_14;
  undefined4 *puStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar7 = 0;
  puStack_10 = (undefined4 *)0x0;
  fStack_14 = 3.37e+38;
  puVar5 = (undefined4 *)0x0;
  if (0 < DAT_00513c30) {
    puVar8 = &DAT_00513c40;
    do {
      iVar3 = thunk_FUN_0040f010(puVar8,&fStack_c);
      if (iVar3 != 0) {
        fVar9 = (float10)fStack_4;
        fVar1 = param_1[2];
        fpatan(-(fVar9 - (float10)fVar1),(float10)fStack_c - (float10)*param_1);
        uVar2 = __ftol();
        uVar4 = (uint)uVar2;
        uVar6 = (uint)param_2;
        if (uVar4 < uVar6) {
          uVar6 = uVar6 - uVar4;
          if (uVar6 < 0x8001) {
LAB_0045d4c0:
            uVar2 = (ushort)uVar6;
          }
          else {
            uVar2 = uVar2 - param_2;
          }
        }
        else {
          uVar6 = uVar4 - uVar6;
          if (uVar6 < 0x8001) goto LAB_0045d4c0;
          uVar2 = param_2 - uVar2;
        }
        if ((uVar2 < 0x2001) &&
           (fVar9 = (float10)(float)(fVar9 - (float10)fVar1),
           fVar9 = extraout_ST0 * extraout_ST0 +
                   ((float10)fStack_8 - (float10)param_1[1]) *
                   ((float10)fStack_8 - (float10)param_1[1]) + fVar9 * fVar9,
           fVar9 < (float10)fStack_14)) {
          fStack_14 = (float)fVar9;
          puStack_10 = puVar8;
        }
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 0xb8;
      puVar5 = puStack_10;
    } while (iVar7 < DAT_00513c30);
  }
  return puVar5;
}


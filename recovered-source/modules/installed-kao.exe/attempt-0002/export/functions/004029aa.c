/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029aa thunk_FUN_0048cde0
 * Signature and identifiers may be inferred. Body: 004029aa-004029ae
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x0048d0d8) */

void thunk_FUN_0048cde0(int param_1,int param_2,float *param_3,undefined4 param_4,int param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  float *pfVar11;
  float afStack_4c [3];
  int iStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  int iStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  int iStack_20;
  int iStack_8;
  int iStack_4;
  
  if (param_5 == 0) {
    pfVar10 = *(float **)(param_1 + 0x18);
    pfVar11 = afStack_4c;
    for (iVar8 = 0xc; iVar8 != 0; iVar8 = iVar8 + -1) {
      *pfVar11 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      pfVar11 = pfVar11 + 1;
    }
    fVar5 = fStack_3c;
    fVar6 = fStack_38;
    fVar7 = fStack_34;
    fVar1 = fStack_2c;
    fVar3 = fStack_28;
    fVar2 = fStack_24;
    if (iStack_40 != 0) goto LAB_0048d1d0;
  }
  else {
    bVar4 = true;
    fVar1 = *param_3;
    fVar3 = param_3[1] + 16.0;
    fVar2 = param_3[2];
    DAT_0058cbe8 = 0;
    iVar8 = thunk_FUN_00444d60();
    if (iVar8 == 0) {
      bVar4 = false;
    }
    else {
      if ((iStack_8 != 0) || (*(int *)(iStack_4 + 0x60) == 0)) {
        bVar4 = false;
      }
      DAT_0058cbe8 = iStack_4;
    }
    __ftol();
    thunk_FUN_00466840();
    thunk_FUN_00466840();
    iVar8 = thunk_FUN_00444d60();
    iVar9 = thunk_FUN_00444d60();
    if (iVar9 + iVar8 != 2) {
      bVar4 = false;
    }
    afStack_4c[1] = fVar3 + 2.0;
    afStack_4c[0] = fVar1;
    afStack_4c[2] = fVar2;
    fStack_3c = fVar1;
    fVar5 = fVar1 + (fVar1 - fVar1);
    fStack_38 = afStack_4c[1];
    fVar6 = (fVar3 - fVar3) + fVar3 + 16.0 + 2.0;
    fStack_34 = fVar2;
    fVar7 = fVar2 + ((fVar2 + 48.0) - fVar2);
    fStack_2c = fVar1;
    fVar1 = fVar1 + ((fVar1 + 48.0) - fVar1);
    fStack_28 = afStack_4c[1];
    fVar3 = (fVar3 - fVar3) + fVar3 + 16.0 + 2.0;
    fStack_24 = fVar2;
    fVar2 = (fVar2 - fVar2) + fVar2;
    if (bVar4) {
LAB_0048d1d0:
      fStack_24 = fVar2;
      fStack_28 = fVar3;
      fStack_2c = fVar1;
      fStack_34 = fVar7;
      fStack_38 = fVar6;
      fStack_3c = fVar5;
      iStack_20 = param_2 * 0x1000000 + 0x999999;
      goto LAB_0048d196;
    }
  }
  iStack_20 = 0;
LAB_0048d196:
  iStack_40 = iStack_20;
  iStack_30 = iStack_20;
  thunk_FUN_00496940();
  return;
}


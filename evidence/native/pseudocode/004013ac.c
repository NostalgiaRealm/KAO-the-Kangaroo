// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004013ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041f1f0(int param_1)

{
  float *pfVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  int iStack_dc;
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  undefined1 auStack_cc [12];
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  undefined4 uStack_98;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined1 auStack_64 [52];
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  undefined1 auStack_1c [28];
  
  cVar2 = *(char *)(param_1 + 0x60);
  if ((cVar2 != 'H') && (cVar2 != '\b')) {
    if (cVar2 != '0') {
      DAT_005238ac = 0;
    }
    if ((*(char *)(param_1 + 0x60) != 'H') && (*(char *)(param_1 + 0x60) != '\b')) {
      thunk_FUN_0041efe0(param_1);
    }
    pfVar1 = (float *)(param_1 + 8);
    thunk_FUN_00407880(auStack_64,pfVar1);
    fStack_2c = fStack_2c - _DAT_004c74f4;
    iVar3 = thunk_FUN_00407b50(param_1,0x42000000);
    if ((((iVar3 != 0) && (DAT_00566998 == 0)) && (iVar3 = *(int *)(param_1 + 0x30), iVar3 != 3)) &&
       ((iVar3 != 5 && (iVar3 != 2)))) {
      DAT_00566998 = 0x104;
      thunk_FUN_00463690(*(short *)(param_1 + 0x18) << 3,0x1e,0);
      thunk_FUN_0040b1d0(0,s_Nin_PaIN8__d_004cf5f4,*(undefined4 *)(param_1 + 0x118));
    }
    if (DAT_004d2d48 == 1) {
      iStack_dc = 4;
    }
    else if (DAT_004d2d48 == 2) {
      iStack_dc = 6;
    }
    else {
      iStack_dc = 8;
    }
    fVar5 = (float10)thunk_FUN_00474d60(0x447a0000);
    if (((fVar5 < (float10)iStack_dc) && (cVar2 = *(char *)(param_1 + 0x60), cVar2 != '\'')) &&
       ((cVar2 != '(' && ((cVar2 != ')' && (cVar2 != '0')))))) {
      fStack_bc = fStack_2c + (float)_DAT_004c71f0;
      fStack_c0 = fStack_30;
      fStack_b8 = fStack_28;
      fStack_2c = fStack_bc;
      fVar6 = (float10)thunk_FUN_00474d60(0x43800000);
      fVar5 = (float10)_DAT_004c74f0;
      fVar7 = (float10)thunk_FUN_00474d60(0x43800000);
      fStack_d4 = 250.0;
      fStack_d8 = (float)((float10)_DAT_004c74ec - fVar7);
      fStack_d0 = (float)(fVar6 + fVar5);
      thunk_FUN_00474d60(0x477fff00);
      uVar4 = __ftol();
      thunk_FUN_00466840(&fStack_d8,&fStack_d8,uVar4);
      fStack_b4 = fStack_30 - fStack_d8;
      fStack_b0 = fStack_2c - fStack_d4;
      fStack_ac = fStack_28 - fStack_d0;
      fStack_30 = fStack_b4;
      fStack_2c = fStack_b0;
      fStack_28 = fStack_ac;
      thunk_FUN_00474d60(0x40000000);
      uStack_98 = __ftol();
      thunk_FUN_004764e0(0x2f,auStack_cc,0,1);
    }
    cVar2 = *(char *)(param_1 + 0x60);
    if ((((cVar2 != '&') && (cVar2 != '\'')) && (cVar2 != '(')) &&
       ((cVar2 != ')' && (cVar2 != '0')))) {
      if (*(int *)(param_1 + 0x254) < 1) {
        DAT_005238a8 = 0;
        *(undefined4 *)(param_1 + 0x254) = 0;
      }
      else {
        *(int *)(param_1 + 0x254) = *(int *)(param_1 + 0x254) + -1;
      }
      iVar3 = thunk_FUN_0041ea20(param_1);
      if (iVar3 == 0) {
        iVar3 = *(int *)(param_1 + 0x24c) + 1;
        *(int *)(param_1 + 0x24c) = iVar3;
        *(int *)(param_1 + 600) = *(int *)(param_1 + 600) + 1;
        if (((DAT_004cf1c4 < iVar3) && (cVar2 = *(char *)(param_1 + 0x60), cVar2 != '&')) &&
           ((cVar2 != '\'' && (cVar2 != ')')))) {
          *(undefined1 *)(param_1 + 0x60) = 0x26;
          *(undefined4 *)(param_1 + 0x250) = 0;
          *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x88);
          *(undefined4 *)(param_1 + 0x228) = 1;
          *(undefined4 *)(param_1 + 0x34) = 0;
          *(float *)(param_1 + 0x270) = *pfVar1;
          uStack_88 = 0xc8c8f0;
          *(undefined4 *)(param_1 + 0x274) = *(undefined4 *)(param_1 + 0xc);
          uStack_98 = 0x80;
          uStack_84 = 1;
          *(undefined4 *)(param_1 + 0x278) = *(undefined4 *)(param_1 + 0x10);
          DAT_00523840 = 0xffffffff;
          fStack_bc = *(float *)(param_1 + 0xc);
          fStack_b4 = *pfVar1 + (float)_DAT_004c72a0;
          fStack_b0 = *(float *)(param_1 + 0xc);
          fStack_ac = *(float *)(param_1 + 0x10) + (float)_DAT_004c72a0;
          fStack_c0 = *pfVar1 - (float)_DAT_004c72a0;
          fStack_b8 = *(float *)(param_1 + 0x10) - (float)_DAT_004c72a0;
          thunk_FUN_00444d60(&fStack_c0,auStack_1c,1,0);
          DAT_004cf1bc = thunk_FUN_004764e0(0,auStack_cc,0,0);
          DAT_0052383c = 0;
        }
      }
    }
  }
  return;
}



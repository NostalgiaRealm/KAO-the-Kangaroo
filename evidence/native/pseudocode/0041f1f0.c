// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041f1f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041f1f0(int param_1)

{
  float *pfVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  int local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  undefined1 local_cc [12];
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  undefined4 local_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined1 local_64 [52];
  float local_30;
  float local_2c;
  float local_28;
  undefined1 local_1c [28];
  
  cVar2 = *(char *)(param_1 + 0x60);
  if ((cVar2 != 'H') && (cVar2 != '\b')) {
    if (cVar2 != '0') {
      DAT_005238ac = 0;
    }
    if ((*(char *)(param_1 + 0x60) != 'H') && (*(char *)(param_1 + 0x60) != '\b')) {
      thunk_FUN_0041efe0(param_1);
    }
    pfVar1 = (float *)(param_1 + 8);
    thunk_FUN_00407880(local_64,pfVar1);
    local_2c = local_2c - _DAT_004c74f4;
    iVar3 = thunk_FUN_00407b50(param_1,0x42000000);
    if ((((iVar3 != 0) && (DAT_00566998 == 0)) && (iVar3 = *(int *)(param_1 + 0x30), iVar3 != 3)) &&
       ((iVar3 != 5 && (iVar3 != 2)))) {
      DAT_00566998 = 0x104;
      thunk_FUN_00463690(*(short *)(param_1 + 0x18) << 3,0x1e,0);
      thunk_FUN_0040b1d0(0,s_Nin_PaIN8__d_004cf5f4,*(undefined4 *)(param_1 + 0x118));
    }
    if (DAT_004d2d48 == 1) {
      local_dc = 4;
    }
    else if (DAT_004d2d48 == 2) {
      local_dc = 6;
    }
    else {
      local_dc = 8;
    }
    fVar5 = (float10)thunk_FUN_00474d60(0x447a0000);
    if (((fVar5 < (float10)local_dc) && (cVar2 = *(char *)(param_1 + 0x60), cVar2 != '\'')) &&
       ((cVar2 != '(' && ((cVar2 != ')' && (cVar2 != '0')))))) {
      local_bc = local_2c + (float)_DAT_004c71f0;
      local_c0 = local_30;
      local_b8 = local_28;
      local_2c = local_bc;
      fVar6 = (float10)thunk_FUN_00474d60(0x43800000);
      fVar5 = (float10)_DAT_004c74f0;
      fVar7 = (float10)thunk_FUN_00474d60(0x43800000);
      local_d4 = 250.0;
      local_d8 = (float)((float10)_DAT_004c74ec - fVar7);
      local_d0 = (float)(fVar6 + fVar5);
      thunk_FUN_00474d60(0x477fff00);
      uVar4 = __ftol();
      thunk_FUN_00466840(&local_d8,&local_d8,uVar4);
      local_b4 = local_30 - local_d8;
      local_b0 = local_2c - local_d4;
      local_ac = local_28 - local_d0;
      local_30 = local_b4;
      local_2c = local_b0;
      local_28 = local_ac;
      thunk_FUN_00474d60(0x40000000);
      local_98 = __ftol();
      thunk_FUN_004764e0(0x2f,local_cc,0,1);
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
          local_88 = 0xc8c8f0;
          *(undefined4 *)(param_1 + 0x274) = *(undefined4 *)(param_1 + 0xc);
          local_98 = 0x80;
          local_84 = 1;
          *(undefined4 *)(param_1 + 0x278) = *(undefined4 *)(param_1 + 0x10);
          DAT_00523840 = 0xffffffff;
          local_bc = *(float *)(param_1 + 0xc);
          local_b4 = *pfVar1 + (float)_DAT_004c72a0;
          local_b0 = *(float *)(param_1 + 0xc);
          local_ac = *(float *)(param_1 + 0x10) + (float)_DAT_004c72a0;
          local_c0 = *pfVar1 - (float)_DAT_004c72a0;
          local_b8 = *(float *)(param_1 + 0x10) - (float)_DAT_004c72a0;
          thunk_FUN_00444d60(&local_c0,local_1c,1,0);
          DAT_004cf1bc = thunk_FUN_004764e0(0,local_cc,0,0);
          DAT_0052383c = 0;
        }
      }
    }
  }
  return;
}



// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402bd5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00407b50(undefined4 *param_1,float param_2)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fStack_38 = DAT_00578d28 + _DAT_004c7114;
  fStack_3c = DAT_00578d24;
  fStack_34 = DAT_00578d2c;
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&fStack_24,&fStack_18,param_1[0xc],(uint)param_1[0xd] % uVar3);
  fStack_c = (fStack_18 + fStack_24) * (float)_DAT_004c7108;
  fStack_8 = (fStack_14 + fStack_20) * (float)_DAT_004c7108;
  fStack_4 = (fStack_10 + fStack_1c) * (float)_DAT_004c7108;
  fStack_3c = fStack_3c - (float)param_1[2];
  fStack_38 = fStack_38 - (float)param_1[3];
  fStack_34 = fStack_34 - (float)param_1[4];
  uVar4 = __ftol();
  thunk_FUN_00466840(&fStack_3c,&fStack_3c,uVar4);
  fVar1 = fStack_c - fStack_3c;
  fStack_2c = fStack_8 - fStack_38;
  fStack_28 = fStack_4 - fStack_34;
  fVar2 = SQRT(fVar1 * fVar1 + fStack_2c * fStack_2c + fStack_28 * fStack_28);
  if (_DAT_004c7084 < fVar2) {
    fVar2 = _DAT_004c707c / fVar2;
    fVar1 = fVar1 * fVar2;
    fStack_2c = fStack_2c * fVar2;
    fStack_28 = fStack_28 * fVar2;
  }
  fStack_2c = fStack_2c * param_2;
  fStack_28 = fStack_28 * param_2;
  fStack_3c = fVar1 * param_2 + fStack_3c;
  if ((((fStack_24 <= fStack_3c) && (fStack_3c <= fStack_18)) &&
      (fStack_20 <= fStack_2c + fStack_38)) &&
     (((fStack_2c + fStack_38 <= fStack_14 && (fStack_1c <= fStack_28 + fStack_34)) &&
      (fStack_28 + fStack_34 <= fStack_10)))) {
    return 1;
  }
  fStack_38 = DAT_00578d28 + _DAT_004c70e0;
  fStack_3c = DAT_00578d24;
  fStack_34 = DAT_00578d2c;
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&fStack_24,&fStack_18,param_1[0xc],(uint)param_1[0xd] % uVar3);
  fStack_c = (fStack_18 + fStack_24) * (float)_DAT_004c7108;
  fStack_8 = (fStack_14 + fStack_20) * (float)_DAT_004c7108;
  fStack_4 = (fStack_10 + fStack_1c) * (float)_DAT_004c7108;
  fStack_3c = fStack_3c - (float)param_1[2];
  fStack_38 = fStack_38 - (float)param_1[3];
  fStack_34 = fStack_34 - (float)param_1[4];
  uVar4 = __ftol();
  thunk_FUN_00466840(&fStack_3c,&fStack_3c,uVar4);
  fStack_c = fStack_c - fStack_3c;
  fStack_2c = fStack_8 - fStack_38;
  fStack_28 = fStack_4 - fStack_34;
  fVar1 = SQRT(fStack_c * fStack_c + fStack_2c * fStack_2c + fStack_28 * fStack_28);
  if (_DAT_004c7084 < fVar1) {
    fVar1 = _DAT_004c707c / fVar1;
    fStack_c = fVar1 * fStack_c;
    fStack_2c = fStack_2c * fVar1;
    fStack_28 = fStack_28 * fVar1;
  }
  fStack_3c = fStack_c * param_2 + fStack_3c;
  fStack_38 = fStack_2c * param_2 + fStack_38;
  fStack_34 = fStack_28 * param_2 + fStack_34;
  if (((fStack_24 <= fStack_3c) && (fStack_3c <= fStack_18)) &&
     ((fStack_20 <= fStack_38 &&
      (((fStack_38 <= fStack_14 && (fStack_1c <= fStack_34)) && (fStack_34 <= fStack_10)))))) {
    return 1;
  }
  return 0;
}



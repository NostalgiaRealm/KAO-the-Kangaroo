/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a8c thunk_FUN_00413360
 * Signature and identifiers may be inferred. Body: 00401a8c-00401a90
 * Decompiler message: 
 */

undefined4
thunk_FUN_00413360(int param_1,float param_2,uint param_3,undefined4 param_4,int param_5,
                  uint param_6)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  uint uVar7;
  float *pfVar8;
  float *pfVar9;
  undefined4 uVar10;
  float afStack_14 [5];
  
  uVar10 = param_6;
  afStack_14[1] = (float)param_3;
  afStack_14[0] = param_2;
  iVar5 = *(int *)(param_1 + 0x40);
  afStack_14[3] = 0.0;
  afStack_14[2] = 0.0;
  afStack_14[4] = 0.0;
  pfVar8 = afStack_14;
  pfVar9 = (float *)(param_1 + 0x8c);
  for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
    *pfVar9 = *pfVar8;
    pfVar8 = pfVar8 + 1;
    pfVar9 = pfVar9 + 1;
  }
  iVar4 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    puVar2 = (undefined4 *)(iVar5 + 0x44);
    do {
      pfVar8 = afStack_14;
      pfVar9 = (float *)(puVar2 + -5);
      for (iVar5 = 5; iVar5 != 0; iVar5 = iVar5 + -1) {
        *pfVar9 = *pfVar8;
        pfVar8 = pfVar8 + 1;
        pfVar9 = pfVar9 + 1;
      }
      iVar4 = iVar4 + 1;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2 = puVar2 + 0x18;
    } while (iVar4 < *(int *)(param_1 + 0x3c));
  }
  if (*(int *)(param_1 + 0x48) == 0) {
    iVar5 = FUN_00411d70(param_1,param_4,param_5,param_6);
  }
  else {
    iVar5 = FUN_00412760(param_1,param_4,param_5,param_6);
  }
  if (iVar5 == 0) {
    return 0;
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    thunk_FUN_00415580(param_1);
    bVar1 = *(byte *)(param_1 + 0xa7);
    if (*(char *)(param_1 + 0xa8) == -1) {
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if (bVar1 != 0xff) {
        param_6 = 2;
      }
      if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
        thunk_FUN_00414bd0(param_1,param_5,bVar1,param_6);
        return 1;
      }
      thunk_FUN_00414840(param_1,param_5,bVar1,param_6);
      return 1;
    }
    (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x28));
    if (bVar1 != 0xff) {
      param_6 = 2;
    }
    if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
      uVar7 = *(uint *)(param_1 + 0xa0) & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar7 == 0) {
        cVar6 = (param_5 != 0) + '\x02';
      }
      else {
        cVar6 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar6);
      uVar3 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                           bVar1,param_5,uVar7,param_6);
      if (uVar7 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar3,*(undefined4 *)(param_1 + 0x54),bVar1,0,1,param_6);
    }
    else {
      thunk_FUN_00414bd0(param_1,param_5,bVar1,param_6);
    }
    if (*(char *)(param_1 + 0xa8) != '\0') {
      (*DAT_005ccda8)(5,2);
      uVar7 = ((uint)*(byte *)(param_1 + 0xa8) * (uint)bVar1) / 0xff;
      param_6 = uVar7 & 0xff;
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if ((char)uVar7 != -1) {
        uVar10 = 2;
      }
      if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
        thunk_FUN_00414840(param_1,param_5,param_6,uVar10);
      }
      else {
        thunk_FUN_00414bd0(param_1,param_5,param_6,uVar10);
      }
      (*DAT_005ccda8)(5,0);
    }
  }
  return 1;
}


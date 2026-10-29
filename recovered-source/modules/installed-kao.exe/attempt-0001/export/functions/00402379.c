/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402379 thunk_FUN_004a2b70
 * Signature and identifiers may be inferred. Body: 00402379-0040237d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a2b70(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  float *pfVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined4 uVar7;
  
  thunk_FUN_0042df00(&DAT_005f0bf0,&DAT_0057d728);
  _DAT_005f0c20 = 0;
  _DAT_005f0c24 = 0;
  _DAT_005f0c28 = 0;
  thunk_FUN_0042cad0(&DAT_005f2dd8);
  thunk_FUN_0042cd70(&DAT_005f2dd8,0x42200000,0x40000000,0x42200000);
  thunk_FUN_0042cbd0(&DAT_005f2dd8,&DAT_005f2dd8,&DAT_005f0bf0);
  if ((DAT_0055b1c4 == 1) || (DAT_0055b1c4 == 2)) {
    uVar7 = 0x40;
    puVar6 = &DAT_005ef3a8;
    puVar5 = &DAT_005f4948;
  }
  else {
    uVar7 = 0x80;
    puVar6 = &DAT_005f0c30;
    puVar5 = &DAT_005efbf0;
  }
  FUN_004a2f80(puVar5,puVar6,&DAT_005f2dd8,uVar7,param_3,1);
  (*DAT_005ccda8)(2,8);
  (*DAT_005ccda8)(1,0);
  if (DAT_0055b1c4 == 3) {
    uVar7 = 2;
  }
  else {
    uVar7 = 0;
  }
  (*DAT_005ccda8)(5,uVar7);
  if (DAT_0055b1c4 == 4) {
    FUN_004a2f80(&DAT_005f4948,&DAT_005ef3a8,&DAT_005f2dd8,0x40,param_3,1);
    thunk_FUN_004a1fc0(&DAT_005f4018,&DAT_005ef3a8,0x31,DAT_0055b080);
    uVar7 = (*DAT_005ccdac)(7);
    (*DAT_005ccda8)(7,0);
    FUN_004a2f80(&DAT_005efbf0,&DAT_005f0c30,&DAT_005f2dd8,0x80,param_3,1);
    thunk_FUN_004a1fc0(&DAT_005f2e18,&DAT_005f0c30,0x60,DAT_0055b084);
    (*DAT_005ccda8)(7,uVar7);
  }
  else if ((DAT_0055b1c4 == 1) || (DAT_0055b1c4 == 2)) {
    thunk_FUN_004a1fc0(&DAT_005f4018,&DAT_005ef3a8,0x31,DAT_0055b084);
  }
  else {
    uVar7 = (*DAT_005ccdac)(7);
    (*DAT_005ccda8)(7,0);
    thunk_FUN_004a1fc0(&DAT_005f2e18,&DAT_005f0c30,0x60,DAT_0055b084);
    (*DAT_005ccda8)(7,uVar7);
  }
  iVar2 = DAT_0055b1c4;
  if (((DAT_0055b1c4 == 4) || (DAT_0055b1c4 == 1)) || (DAT_0055b1c4 == 2)) {
    fVar1 = _DAT_0055ad14 * _DAT_005efba8 + _DAT_0055ad14 * _DAT_005efba8;
    _DAT_005f5148 = _DAT_005f5148 + fVar1;
    if (1024.0 < _DAT_005f5148) {
      fVar1 = fVar1 - 1024.0;
      _DAT_005f5148 = _DAT_005f5148 - 1024.0;
    }
    pfVar3 = (float *)&DAT_005f403c;
    do {
      pfVar4 = pfVar3 + 0xc;
      pfVar3[-1] = fVar1 + pfVar3[-1];
      *pfVar3 = fVar1 + *pfVar3;
      pfVar3[1] = fVar1 + pfVar3[1];
      pfVar3[2] = fVar1 + pfVar3[2];
      pfVar3 = pfVar4;
    } while (pfVar4 < &DAT_005f496c);
  }
  _DAT_005efba8 = 0.0;
  if (iVar2 == 2) {
    FUN_004a2f80(&DAT_005f4948,&DAT_005ef3a8,&DAT_005f2dd8,0x40,0xbf800000,1);
    thunk_FUN_004a1fc0(&DAT_005f4018,&DAT_005ef3a8,0x31,DAT_0055b084);
  }
  (*DAT_005ccda8)(5,1);
  uVar7 = (*DAT_005ccdac)(7);
  (*DAT_005ccda8)(7,0);
  puVar5 = &DAT_005f1f38;
  do {
    if (*(int *)(puVar5 + 0xb0) != 0) {
      FUN_004a2f80(puVar5,&DAT_005ef3a8,&DAT_005f2dd8,4,0x3f800000,0);
      thunk_FUN_004a1fc0(puVar5 + 0x80,&DAT_005ef3a8,1,*(undefined4 *)(puVar5 + 0xd0));
    }
    puVar5 = puVar5 + 0x1d4;
  } while ((int)puVar5 < 0x5f2dd8);
  (*DAT_005ccda8)(7,uVar7);
  (*DAT_005ccda8)(1,1);
  (*DAT_005ccda8)(5,0);
  return;
}


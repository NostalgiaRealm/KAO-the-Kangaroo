/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402757 thunk_FUN_004136d0
 * Signature and identifiers may be inferred. Body: 00402757-0040275b
 * Decompiler message: 
 */

undefined4
thunk_FUN_004136d0(int param_1,float param_2,uint param_3,undefined4 param_4,uint param_5,
                  undefined4 param_6,undefined4 param_7,int param_8,uint param_9)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  float *pfVar7;
  uint uVar8;
  float *pfVar9;
  undefined4 uVar10;
  float afStack_14 [4];
  undefined4 uStack_4;
  
  uVar10 = param_9;
  afStack_14[1] = (float)param_3;
  afStack_14[0] = param_2;
  afStack_14[3] = (float)param_5;
  uStack_4 = param_6;
  afStack_14[2] = (float)param_4;
  iVar5 = *(int *)(param_1 + 0x40);
  pfVar7 = afStack_14;
  pfVar9 = (float *)(param_1 + 0x8c);
  for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
    *pfVar9 = *pfVar7;
    pfVar7 = pfVar7 + 1;
    pfVar9 = pfVar9 + 1;
  }
  iVar4 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    puVar2 = (undefined4 *)(iVar5 + 0x44);
    do {
      pfVar7 = afStack_14;
      pfVar9 = (float *)(puVar2 + -5);
      for (iVar5 = 5; iVar5 != 0; iVar5 = iVar5 + -1) {
        *pfVar9 = *pfVar7;
        pfVar7 = pfVar7 + 1;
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
    iVar5 = FUN_00411d70(param_1,param_7,param_8,param_9);
  }
  else {
    iVar5 = FUN_00412760(param_1,param_7,param_8);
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
        param_9 = 2;
      }
      if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
        thunk_FUN_00414bd0(param_1,param_8,bVar1,param_9);
        return 1;
      }
      thunk_FUN_00414840(param_1,param_8,bVar1,param_9);
      return 1;
    }
    (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x28));
    if (bVar1 != 0xff) {
      param_9 = 2;
    }
    if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
      thunk_FUN_00414840(param_1,param_8,bVar1,param_9);
    }
    else {
      thunk_FUN_00414bd0(param_1,param_8,bVar1,param_9);
    }
    if (*(char *)(param_1 + 0xa8) != '\0') {
      (*DAT_005ccda8)(5,2);
      uVar8 = ((uint)*(byte *)(param_1 + 0xa8) * (uint)bVar1) / 0xff;
      param_9 = uVar8 & 0xff;
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if ((char)uVar8 != -1) {
        uVar10 = 2;
      }
      if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
        uVar8 = *(uint *)(param_1 + 0xa0) & 1;
        if (DAT_004dfa41 == '\x02') {
          (*DAT_005ccda8)(3,0);
        }
        if (uVar8 == 0) {
          cVar6 = (param_8 != 0) + '\x02';
        }
        else {
          cVar6 = '\x01';
        }
        (*DAT_005ccda8)(4,cVar6);
        uVar3 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50)
                             ,param_9,param_8,uVar8,uVar10);
        if (uVar8 == 0) {
          (*DAT_005ccda8)(4,1);
        }
        FUN_004142f0(param_1,uVar3,*(undefined4 *)(param_1 + 0x54),param_9,0,1,uVar10);
      }
      else {
        thunk_FUN_00414bd0(param_1,param_8,param_9,uVar10);
      }
      (*DAT_005ccda8)(5,0);
    }
  }
  return 1;
}


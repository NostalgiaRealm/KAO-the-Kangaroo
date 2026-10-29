/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402dc4 thunk_FUN_00413a60
 * Signature and identifiers may be inferred. Body: 00402dc4-00402dc8
 * Decompiler message: 
 */

undefined4
thunk_FUN_00413a60(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  undefined4 param_5,undefined4 param_6,undefined4 param_7,int param_8,uint param_9)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined4 auStack_14 [4];
  undefined4 uStack_4;
  
  uVar11 = param_9;
  auStack_14[0] = param_2;
  auStack_14[1] = param_3;
  uStack_4 = param_6;
  auStack_14[3] = param_5;
  auStack_14[2] = param_4;
  iVar6 = *(int *)(param_1 + 0x40);
  iVar7 = 0;
  puVar2 = auStack_14;
  puVar8 = (undefined4 *)(param_1 + 0x8c);
  for (iVar5 = 5; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar8 = puVar8 + 1;
  }
  if (0 < *(int *)(param_1 + 0x3c)) {
    puVar2 = (undefined4 *)(iVar6 + 0x44);
    do {
      puVar8 = auStack_14;
      puVar10 = puVar2 + -5;
      for (iVar6 = 5; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar10 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar10 = puVar10 + 1;
      }
      iVar7 = iVar7 + 1;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2 = puVar2 + 0x18;
    } while (iVar7 < *(int *)(param_1 + 0x3c));
  }
  if (*(int *)(param_1 + 0x48) == 0) {
    iVar6 = FUN_00411d70(param_1,param_7,param_8,param_9);
  }
  else {
    iVar6 = FUN_00412760(param_1,param_7,param_8);
  }
  if (iVar6 == 0) {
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
      uVar9 = ((uint)bVar1 * (uint)*(byte *)(param_1 + 0xa8)) / 0xff;
      param_9 = uVar9 & 0xff;
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if ((char)uVar9 != -1) {
        uVar11 = 2;
      }
      if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
        uVar9 = *(uint *)(param_1 + 0xa0) & 1;
        if (DAT_004dfa41 == '\x02') {
          (*DAT_005ccda8)(3,0);
        }
        if (uVar9 == 0) {
          cVar4 = (param_8 != 0) + '\x02';
        }
        else {
          cVar4 = '\x01';
        }
        (*DAT_005ccda8)(4,cVar4);
        uVar3 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50)
                             ,param_9,param_8,uVar9,uVar11);
        if (uVar9 == 0) {
          (*DAT_005ccda8)(4,1);
        }
        FUN_004142f0(param_1,uVar3,*(undefined4 *)(param_1 + 0x54),param_9,0,1,uVar11);
      }
      else {
        thunk_FUN_00414bd0(param_1,param_8,param_9,uVar11);
      }
      (*DAT_005ccda8)(5,0);
    }
  }
  return 1;
}


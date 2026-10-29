/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040288d thunk_FUN_00411970
 * Signature and identifiers may be inferred. Body: 0040288d-00402891
 * Decompiler message: 
 */

undefined4 thunk_FUN_00411970(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  
  uVar4 = param_4;
  if (*(int *)(param_1 + 0x48) == 0) {
    iVar3 = FUN_00411d70(param_1,param_2,param_3,param_4);
  }
  else {
    iVar3 = FUN_00412760(param_1,param_2,param_3,param_4);
  }
  if (iVar3 == 0) {
    return 0;
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    thunk_FUN_00415580(param_1);
    bVar1 = *(byte *)(param_1 + 0xa7);
    if (*(char *)(param_1 + 0xa8) == -1) {
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if (bVar1 != 0xff) {
        param_4 = 2;
      }
      if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
        thunk_FUN_00414bd0(param_1,param_3,bVar1,param_4);
        return 1;
      }
      uVar6 = *(uint *)(param_1 + 0xa0) & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar6 == 0) {
        cVar2 = (param_3 != 0) + '\x02';
      }
      else {
        cVar2 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar2);
      uVar4 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                           bVar1,param_3,uVar6,param_4);
      if (uVar6 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar4,*(undefined4 *)(param_1 + 0x54),bVar1,0,1,param_4);
      return 1;
    }
    (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x28));
    if (bVar1 != 0xff) {
      param_4 = 2;
    }
    if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
      uVar6 = *(uint *)(param_1 + 0xa0) & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar6 == 0) {
        cVar2 = (param_3 != 0) + '\x02';
      }
      else {
        cVar2 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar2);
      uVar5 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                           bVar1,param_3,uVar6,param_4);
      if (uVar6 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar5,*(undefined4 *)(param_1 + 0x54),bVar1,0,1,param_4);
    }
    else {
      thunk_FUN_00414bd0(param_1,param_3,bVar1,param_4);
    }
    if (*(char *)(param_1 + 0xa8) != '\0') {
      (*DAT_005ccda8)(5,2);
      uVar6 = ((uint)bVar1 * (uint)*(byte *)(param_1 + 0xa8)) / 0xff;
      param_4 = uVar6 & 0xff;
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if ((char)uVar6 != -1) {
        uVar4 = 2;
      }
      if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
        uVar6 = *(uint *)(param_1 + 0xa0) & 1;
        if (DAT_004dfa41 == '\x02') {
          (*DAT_005ccda8)(3,0);
        }
        if (uVar6 == 0) {
          cVar2 = (param_3 != 0) + '\x02';
        }
        else {
          cVar2 = '\x01';
        }
        (*DAT_005ccda8)(4,cVar2);
        uVar5 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50)
                             ,param_4,param_3,uVar6,uVar4);
        if (uVar6 == 0) {
          (*DAT_005ccda8)(4,1);
        }
        FUN_004142f0(param_1,uVar5,*(undefined4 *)(param_1 + 0x54),param_4,0,1,uVar4);
      }
      else {
        thunk_FUN_00414bd0(param_1,param_3,param_4,uVar4);
      }
      (*DAT_005ccda8)(5,0);
    }
  }
  return 1;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402031 thunk_FUN_00413f60
 * Signature and identifiers may be inferred. Body: 00402031-00402035
 * Decompiler message: 
 */

void thunk_FUN_00413f60(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char cVar3;
  uint uVar4;
  
  if (*(char *)(param_1 + 0xa8) != -1) {
    (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x28));
    uVar1 = param_4;
    if ((char)param_3 != -1) {
      uVar1 = 2;
    }
    if ((DAT_004dfa41 == '\x01') || (DAT_004dfa41 == '\x02')) {
      uVar4 = *(uint *)(param_1 + 0xa0) & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar4 == 0) {
        cVar3 = (param_2 != 0) + '\x02';
      }
      else {
        cVar3 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar3);
      uVar2 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                           param_3,param_2,uVar4,uVar1);
      if (uVar4 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar2,*(undefined4 *)(param_1 + 0x54),param_3,0,1,uVar1);
    }
    else {
      thunk_FUN_00414bd0(param_1,param_2,param_3,uVar1);
    }
    if (*(char *)(param_1 + 0xa8) != '\0') {
      (*DAT_005ccda8)(5,2);
      uVar4 = ((param_3 & 0xff) * (uint)*(byte *)(param_1 + 0xa8)) / 0xff;
      param_3 = uVar4 & 0xff;
      (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
      if ((char)uVar4 != -1) {
        param_4 = 2;
      }
      if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
        thunk_FUN_00414bd0(param_1,param_2,param_3,param_4);
        (*DAT_005ccda8)(5,0);
        return;
      }
      uVar4 = *(uint *)(param_1 + 0xa0) & 1;
      if (DAT_004dfa41 == '\x02') {
        (*DAT_005ccda8)(3,0);
      }
      if (uVar4 == 0) {
        cVar3 = (param_2 != 0) + '\x02';
      }
      else {
        cVar3 = '\x01';
      }
      (*DAT_005ccda8)(4,cVar3);
      uVar1 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                           param_3,param_2,uVar4,param_4);
      if (uVar4 == 0) {
        (*DAT_005ccda8)(4,1);
      }
      FUN_004142f0(param_1,uVar1,*(undefined4 *)(param_1 + 0x54),param_3,0,1,param_4);
      (*DAT_005ccda8)(5,0);
    }
    return;
  }
  (*DAT_005ccda8)(3,*(undefined4 *)(param_1 + 0x2c));
  if ((char)param_3 != -1) {
    param_4 = 2;
  }
  if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
    thunk_FUN_00414bd0(param_1,param_2,param_3,param_4);
    return;
  }
  uVar4 = *(uint *)(param_1 + 0xa0) & 1;
  if (DAT_004dfa41 == '\x02') {
    (*DAT_005ccda8)(3,0);
  }
  if (uVar4 == 0) {
    cVar3 = (param_2 != 0) + '\x02';
  }
  else {
    cVar3 = '\x01';
  }
  (*DAT_005ccda8)(4,cVar3);
  uVar1 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                       param_3,param_2,uVar4,param_4);
  if (uVar4 == 0) {
    (*DAT_005ccda8)(4,1);
  }
  FUN_004142f0(param_1,uVar1,*(undefined4 *)(param_1 + 0x54),param_3,0,1,param_4);
  return;
}


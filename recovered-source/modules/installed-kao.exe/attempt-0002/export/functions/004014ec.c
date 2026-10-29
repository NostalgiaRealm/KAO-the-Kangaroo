/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014ec reviewed_ilt_target_00413240
 * Signature and identifiers may be inferred. Body: 004014ec-004014f0
 * Decompiler message: 
 */

void reviewed_ilt_target_00413240
               (int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  (*DAT_005ccda8)(3,param_4);
  uVar3 = 2;
  if ((char)param_3 == -1) {
    uVar3 = param_5;
  }
  if ((DAT_004dfa41 != '\x01') && (DAT_004dfa41 != '\x02')) {
    thunk_FUN_00414bd0(param_1,param_2,param_3,uVar3);
    return;
  }
  uVar4 = *(uint *)(param_1 + 0xa0) & 1;
  if (DAT_004dfa41 == '\x02') {
    (*DAT_005ccda8)(3,0);
  }
  if (uVar4 == 0) {
    cVar1 = (param_2 != 0) + '\x02';
  }
  else {
    cVar1 = '\x01';
  }
  (*DAT_005ccda8)(4,cVar1);
  uVar2 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                       param_3,param_2,uVar4,uVar3);
  if (uVar4 == 0) {
    (*DAT_005ccda8)(4,1);
  }
  FUN_004142f0(param_1,uVar2,*(undefined4 *)(param_1 + 0x54),param_3,0,1,uVar3);
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040320b thunk_FUN_00414840
 * Signature and identifiers may be inferred. Body: 0040320b-0040320f
 * Decompiler message: 
 */

void thunk_FUN_00414840(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(param_1 + 0xa0) & 1;
  if (DAT_004dfa41 == '\x02') {
    (*DAT_005ccda8)(3,0);
  }
  if (uVar3 == 0) {
    cVar1 = (param_2 != 0) + '\x02';
  }
  else {
    cVar1 = '\x01';
  }
  (*DAT_005ccda8)(4,cVar1);
  uVar2 = FUN_004142f0(param_1,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x50),
                       param_3,param_2,uVar3,param_4);
  if (uVar3 == 0) {
    (*DAT_005ccda8)(4,1);
  }
  FUN_004142f0(param_1,uVar2,*(undefined4 *)(param_1 + 0x54),param_3,0,1,param_4);
  return;
}


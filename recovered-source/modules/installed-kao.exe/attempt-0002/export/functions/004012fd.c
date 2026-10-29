/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012fd thunk_FUN_0043f300
 * Signature and identifiers may be inferred. Body: 004012fd-00401301
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043f300(undefined4 param_1,int param_2,int param_3)

{
  char cVar1;
  char *_Str1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  undefined4 *puVar5;
  
  if ((param_2 < 0) || (3 < param_2)) {
    thunk_FUN_0042ec60(s_Slot__i_out_of_range__004d1ecc,param_2);
  }
  iVar2 = -1;
  _Str1 = (char *)(&DAT_00545db4)[param_3];
  pcVar4 = _Str1;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  if (iVar2 == -2) {
    (&DAT_005b4538)[param_2] = 0xffffffff;
    return 1;
  }
  uVar3 = 0;
  puVar5 = &DAT_005b4518;
  if (DAT_005b4510 != 0) {
    do {
      iVar2 = __strcmpi(_Str1,(char *)*puVar5);
      if (iVar2 == 0) break;
      puVar5 = puVar5 + 2;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_005b4510);
  }
  if (uVar3 == DAT_005b4510) {
    thunk_FUN_0042ec60(s_Pictogram___s__not_found__004d1eac,_Str1);
  }
  (&DAT_005b4538)[param_2] = uVar3;
  return 1;
}


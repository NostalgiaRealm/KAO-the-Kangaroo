/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401690 thunk_FUN_00441410
 * Signature and identifiers may be inferred. Body: 00401690-00401694
 * Decompiler message: 
 */

void thunk_FUN_00441410(char *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined4 *puVar8;
  
  for (pcVar6 = param_1; (iVar2 = FUN_004b33e5((int)*pcVar6), iVar2 != 0 || (*pcVar6 == '_'));
      pcVar6 = pcVar6 + 1) {
  }
  iVar2 = -1;
  pcVar7 = param_1;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    cVar1 = *pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (cVar1 != '\0');
  if ((iVar2 == -2) ||
     (((iVar2 = FUN_004b32c2((int)*param_1), iVar2 == 0 && (*param_1 != '_')) ||
      (iVar2 = FUN_004b3395(*pcVar6), iVar2 == 0)))) {
    thunk_FUN_0043ffd0(s_symbol_expected_after__DEFINE___004d24f4);
  }
  *pcVar6 = '\0';
  uVar3 = thunk_FUN_0042ef00(pcVar6 + 1);
  iVar2 = 0;
  if (0 < DAT_005495d8) {
    puVar8 = &DAT_005475c0;
    do {
      iVar4 = __strcmpi((char *)*puVar8,param_1);
      if (iVar4 == 0) break;
      iVar2 = iVar2 + 1;
      puVar8 = puVar8 + 2;
    } while (iVar2 < DAT_005495d8);
  }
  if (iVar2 != DAT_005495d8) {
    thunk_FUN_0049a740((&DAT_005475c4)[iVar2 * 2],0x7f4,s_C__Tate_Tatuator_denis_asrc_even_004d22b8)
    ;
    uVar3 = thunk_FUN_0049a270(uVar3,0x7f5,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    (&DAT_005475c4)[iVar2 * 2] = uVar3;
    return;
  }
  iVar2 = DAT_005495d8;
  if (0x3ff < DAT_005495d8) {
    thunk_FUN_0042ec60(s_Too_many_defines__004d24dc);
    iVar2 = DAT_005495d8;
  }
  DAT_005495d8 = iVar2 + 1;
  uVar5 = thunk_FUN_0049a270(param_1,0x7ef,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
  (&DAT_005475c0)[iVar2 * 2] = uVar5;
  uVar3 = thunk_FUN_0049a270(uVar3,0x7f0,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
  (&DAT_005475c4)[iVar2 * 2] = uVar3;
  return;
}


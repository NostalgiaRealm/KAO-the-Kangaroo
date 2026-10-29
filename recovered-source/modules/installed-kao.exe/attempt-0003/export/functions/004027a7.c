/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004027a7 thunk_FUN_004b0e70
 * Signature and identifiers may be inferred. Body: 004027a7-004027ab
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x004b103d) */

void thunk_FUN_004b0e70(void)

{
  undefined *puVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  undefined **ppuVar5;
  int iVar6;
  undefined **ppuStack_434;
  undefined *puStack_430;
  undefined4 uStack_41c;
  char acStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  pcStack_8 = reviewed_callback_004c5501;
  pvStack_c = ExceptionList;
  uStack_4 = 1;
  ExceptionList = &pvStack_c;
  thunk_FUN_004737d0(s_text_cheatspc_def_004e0648,0,1,1,1);
  uStack_4 = 2;
  thunk_FUN_00473140(s_KeyCheatStart_004e0638,acStack_40c);
  pcVar2 = (char *)thunk_FUN_0042ef00(acStack_40c);
  iVar6 = 0;
  ppuVar5 = &PTR_DAT_004df95c;
  do {
    iVar3 = __strcmpi(pcVar2,*ppuVar5);
    if (iVar3 == 0) goto LAB_004b0f27;
    ppuVar5 = ppuVar5 + 1;
    iVar6 = iVar6 + 1;
  } while ((int)ppuVar5 < 0x4df994);
  thunk_FUN_0042ec60(s__s__bad_key_description___s__key_004e05fc,uStack_41c,pcVar2,
                     s_KeyCheatStart_004e0638);
  iVar6 = 0;
LAB_004b0f27:
  ppuStack_434 = &PTR_s_SeqNextLevel_004dfec0;
  puStack_430 = &DAT_00644de0;
  DAT_0064734c = iVar6;
LAB_004b0f3d:
  thunk_FUN_00473140(*ppuStack_434,acStack_40c);
  pcVar2 = acStack_40c;
  do {
    pcVar4 = _strchr(pcVar2,0x2c);
    if (pcVar4 != (char *)0x0) {
      *pcVar4 = '\0';
    }
    if (9 < *(uint *)(puStack_430 + 0x28)) {
      thunk_FUN_0042ec60(s_Sequence_too_long__max__i_keys__004e05d4,10);
    }
    puVar1 = *ppuStack_434;
    pcVar2 = (char *)thunk_FUN_0042ef00(pcVar2);
    iVar6 = 0;
    ppuVar5 = &PTR_DAT_004df95c;
    do {
      iVar3 = __strcmpi(pcVar2,*ppuVar5);
      if (iVar3 == 0) goto LAB_004b0fcf;
      ppuVar5 = ppuVar5 + 1;
      iVar6 = iVar6 + 1;
    } while ((int)ppuVar5 < 0x4df994);
    thunk_FUN_0042ec60(s__s__bad_key_description___s__key_004e05fc,uStack_41c,pcVar2,puVar1);
    iVar6 = 0;
LAB_004b0fcf:
    *(int *)(puStack_430 + *(int *)(puStack_430 + 0x28) * 4) = iVar6;
    *(int *)(puStack_430 + 0x28) = *(int *)(puStack_430 + 0x28) + 1;
    if (pcVar4 == (char *)0x0) break;
    pcVar2 = (char *)thunk_FUN_0042ef00(pcVar4 + 1);
  } while( true );
  puStack_430 = puStack_430 + 0x2c;
  ppuStack_434 = ppuStack_434 + 1;
  if (0x644f6b < (int)puStack_430) {
    uStack_4 = 3;
    thunk_FUN_00473bd0();
    ExceptionList = pvStack_c;
    return;
  }
  goto LAB_004b0f3d;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b31 thunk_FUN_00434880
 * Signature and identifiers may be inferred. Body: 00401b31-00401b35
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00434880(char *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piVar6;
  bool bVar7;
  
  thunk_FUN_0042ebd0(s____________playing__begin___s____004d0788,param_2);
  DAT_005261b0 = thunk_FUN_0049ac00(param_2,1,0x53e,s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar1 = thunk_FUN_0049b0f0(DAT_005261b0,0x53f,s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  if (uVar1 < 0x35) {
    thunk_FUN_0042ec60(s__s__invalid_demofile__no_header__004d0760,param_2);
  }
  DAT_005261ec = (undefined4 *)
                 thunk_FUN_0049a8d0(uVar1,DAT_005261b0,0x541,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  _DAT_005261fc = 1;
  puVar3 = DAT_005261ec;
  puVar5 = &DAT_005261b8;
  for (iVar2 = 0xd; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_0049aa80(DAT_005261b0,0x544,s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  iVar2 = 2;
  bVar7 = true;
  DAT_005261b0 = 0;
  piVar4 = &DAT_005261b8;
  piVar6 = &DAT_004d0678;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    bVar7 = *piVar4 == *piVar6;
    piVar4 = piVar4 + 1;
    piVar6 = piVar6 + 1;
  } while (bVar7);
  DAT_005261f0 = uVar1;
  if (!bVar7) {
    thunk_FUN_0042ec60(s__s__invalid_demofile__bad_file_m_004d0730,param_2);
  }
  if (DAT_005261c0 != 4) {
    thunk_FUN_0042ec60(s__s__invalid_demofile__bad_versio_004d0700,param_2,DAT_005261c0);
  }
  if (param_1 != (char *)0x0) {
    _strncpy(param_1,&DAT_005261c8,0x20);
  }
  thunk_FUN_0042ebd0(s____i_frames_004d06f0,DAT_005261c4);
  return;
}


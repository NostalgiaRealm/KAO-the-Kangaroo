/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403143 thunk_FUN_004a4310
 * Signature and identifiers may be inferred. Body: 00403143-00403147
 * Decompiler message: 
 */

void thunk_FUN_004a4310(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  undefined1 auStack_414 [4];
  undefined1 auStack_410 [4];
  undefined1 auStack_40c [4];
  undefined1 auStack_408 [4];
  undefined1 auStack_404 [4];
  undefined1 auStack_400 [1024];
  
  iVar3 = -1;
  pcVar4 = (char *)&DAT_0055a0dc;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  if ((iVar3 != -2) && (DAT_00557d44 == 0)) {
    FUN_004b364e(auStack_400,s_world__s_savegame__s_bin_004df838,param_1,&DAT_0055a0dc);
    iVar3 = thunk_FUN_0049b240(auStack_400);
    if (iVar3 != 0) goto LAB_004a4377;
  }
  FUN_004b364e(auStack_400,s_world__s_savegame_bin_004df81c,param_1);
LAB_004a4377:
  thunk_FUN_0042ebd0(s_Load__State___s___004df804,auStack_400);
  uVar2 = thunk_FUN_0049ac00(auStack_400,1,100,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(&DAT_00578d24,0xc,uVar2,0x36,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(&DAT_00578d1c,6,uVar2,0x37,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(&DAT_004daacc,4,uVar2,0x38,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  if (DAT_005581c8 != 0) {
    DAT_00578d24 = DAT_005581cc;
    DAT_00578d28 = DAT_005581d0;
    DAT_00578d2c = DAT_005581d4;
  }
  thunk_FUN_0049a830(auStack_404,4,uVar2,0x47,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(auStack_40c,4,uVar2,0x48,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(auStack_414,4,uVar2,0x49,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(auStack_410,4,uVar2,0x4a,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_0049a830(auStack_408,4,uVar2,0x4b,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  thunk_FUN_00429a10(uVar2);
  thunk_FUN_0049aa80(uVar2,0x68,s_C__Tate_Tatuator_denis_asrc_stat_004df7d4);
  return;
}


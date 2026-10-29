/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a44f0 reviewed_ilt_target_004a44f0
 * Signature and identifiers may be inferred. Body: 004a44f0-004a45fa
 * Decompiler message: 
 */

void reviewed_ilt_target_004a44f0(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined1 auStack_400 [1024];
  
  if (DAT_005cce4c == 0) {
    iVar2 = -1;
    pcVar3 = (char *)&DAT_0055a0dc;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    if (iVar2 != -2) {
      FUN_004b364e(auStack_400,s__s_world__s_savegame__s_bin_004df87c,&DAT_00559ca0,param_1,
                   &DAT_0055a0dc);
      iVar2 = FUN_004b4199(auStack_400,&DAT_004dee20);
      if (iVar2 == 0) {
        thunk_FUN_0042ec60(s__s__unable_to_create_file__004df858,auStack_400);
      }
      FUN_004b3eeb(&DAT_00578d24,0xc,1,iVar2);
      FUN_004b3eeb(&DAT_00578d1c,6,1,iVar2);
      FUN_004b3eeb(&DAT_004daacc,4,1,iVar2);
      FUN_004b3eeb(&DAT_00632ca0,4,1,iVar2);
      FUN_004b3eeb(&DAT_00632ca4,4,1,iVar2);
      FUN_004b3eeb(&DAT_00632ca8,4,1,iVar2);
      FUN_004b3eeb(&DAT_00632cac,4,1,iVar2);
      FUN_004b3eeb(&DAT_00632cb0,4,1,iVar2);
      reviewed_ilt_target_004298f0(iVar2);
      FUN_004b40cc(iVar2);
    }
  }
  return;
}


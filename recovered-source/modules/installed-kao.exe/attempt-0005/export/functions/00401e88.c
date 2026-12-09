/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e88 reviewed_ilt_target_0040f6e0
 * Signature and identifiers may be inferred. Body: 00401e88-00401e8c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0040f6e0(char *param_1,uint param_2)

{
  undefined4 *puVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  int iStack_414;
  int iStack_410;
  int iStack_40c;
  undefined4 uStack_408;
  undefined4 uStack_404;
  undefined1 auStack_400 [1024];
  
  uVar4 = 0xffffffff;
  pcVar5 = param_1;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    cVar2 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar2 != '\0');
  if (5 < (int)(~uVar4 - 1)) {
    iVar3 = __strcmpi(param_1 + (~uVar4 - 4),(char *)0x4cde78);
    iStack_40c = 1;
    if (iVar3 == 0) goto LAB_0040f728;
  }
  iStack_40c = 0;
LAB_0040f728:
  _DAT_00521948 = thunk_FUN_0049a380(param_2 * 8,0x1b,s_C__Tate_Tatuator_denis_asrc_anim_004cde44);
  uVar4 = 0;
  _DAT_0052194c = param_2;
  if (param_2 != 0) {
    do {
      puVar1 = (undefined4 *)(_DAT_00521948 + uVar4 * 8);
      FUN_004b364e(auStack_400,param_1,uVar4);
      if (iStack_40c == 0) {
        thunk_FUN_004524a0(&uStack_404,&uStack_408,&iStack_414,&iStack_410,auStack_400);
      }
      else {
        thunk_FUN_00453150(&uStack_404,&uStack_408,&iStack_414,&iStack_410,auStack_400);
      }
      if (uVar4 == 0) {
        _DAT_00521944 = iStack_414;
        _DAT_00521940 = iStack_410;
      }
      else if ((_DAT_00521944 != iStack_414) || (_DAT_00521940 != iStack_410)) {
        thunk_FUN_0042ec60(s__s__Invalid_bitmap_dims__004cde24,auStack_400);
      }
      uVar4 = uVar4 + 1;
      *puVar1 = uStack_404;
      puVar1[1] = uStack_408;
    } while (uVar4 < param_2);
  }
  return;
}


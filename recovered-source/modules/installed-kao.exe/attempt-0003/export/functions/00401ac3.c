/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ac3 reviewed_ilt_target_00460d50
 * Signature and identifiers may be inferred. Body: 00401ac3-00401ac7
 * Decompiler message: 
 */

void reviewed_ilt_target_00460d50(char *param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  char *_Str;
  undefined4 *puVar6;
  
  iVar5 = 0;
  if (0 < DAT_00566248) {
    puVar6 = &DAT_00566c80;
    do {
      iVar2 = __strcmpi((char *)*puVar6,param_1);
      if (iVar2 == 0) {
        if (puVar6[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        _Str = (char *)puVar6[1];
        puVar6[2] = 1;
        goto LAB_00460da1;
      }
      iVar5 = iVar5 + 1;
      puVar6 = puVar6 + 3;
    } while (iVar5 < DAT_00566248);
  }
  if (iVar5 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,param_1);
  }
  _Str = (char *)0x0;
LAB_00460da1:
  cVar1 = *_Str;
  while( true ) {
    if (cVar1 == '\0') {
      return;
    }
    pcVar3 = _strchr(_Str,0x2c);
    if (pcVar3 != (char *)0x0) {
      *pcVar3 = '\0';
    }
    uVar4 = thunk_FUN_0042ef00(_Str);
    iVar5 = thunk_FUN_00413e50(&DAT_005660d0,uVar4);
    if (iVar5 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,param_1,uVar4);
    }
    *(byte *)((int)&DAT_00578c98 + iVar5) = *(byte *)((int)&DAT_00578c98 + iVar5) | param_2;
    if (pcVar3 == (char *)0x0) break;
    cVar1 = pcVar3[1];
    _Str = pcVar3 + 1;
  }
  return;
}


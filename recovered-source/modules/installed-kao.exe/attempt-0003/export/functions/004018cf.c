/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018cf thunk_FUN_0045b0b0
 * Signature and identifiers may be inferred. Body: 004018cf-004018d3
 * Decompiler message: 
 */

void thunk_FUN_0045b0b0(undefined4 param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *_Str1;
  char *pcVar4;
  undefined4 uStack_428;
  undefined4 uStack_424;
  int iStack_420;
  undefined4 uStack_41c;
  undefined4 uStack_418;
  undefined4 uStack_414;
  undefined4 uStack_410;
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c52b6;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  FUN_004b364e(auStack_40c,s_world__s_misc_def_004da480,param_1);
  uStack_428 = 0;
  uStack_424 = 0;
  iStack_420 = 0;
  uStack_41c = 0;
  uStack_418 = 0;
  uStack_414 = 0;
  uStack_410 = 0;
  uStack_4 = 1;
  thunk_FUN_004737d0(auStack_40c,1,1,1,1);
  FUN_0045b770(&uStack_428);
  thunk_FUN_00473bd0();
  DAT_0055b084 = FUN_0045b2d0(&DAT_0055ad4c,DAT_0055ad2c,&DAT_0055b1bc);
  DAT_0055b080 = FUN_0045b2d0(&DAT_0055b08c,DAT_0055acec,&DAT_0055ad04);
  DAT_0055ae54 = thunk_FUN_00453440(&DAT_0055ae68,s_misc__004da478,DAT_0055ad10 != 0,0,0);
  _Str1 = (char *)&DAT_005f200c;
  do {
    iVar3 = -1;
    pcVar4 = _Str1;
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    if (iVar3 == -2) {
LAB_0045b1d5:
      _Str1[-0xffffffff00000004] = '\0';
      _Str1[-0xffffffff00000003] = '\0';
      _Str1[-0xffffffff00000002] = '\0';
      _Str1[-0xffffffff00000001] = '\0';
    }
    else {
      iVar3 = __strcmpi(_Str1,(char *)&DAT_004cd6e0);
      if (iVar3 == 0) goto LAB_0045b1d5;
      uVar2 = thunk_FUN_00453440(_Str1,s_misc_sky__004da46c,0,0,0);
      *(undefined4 *)(_Str1 + -4) = uVar2;
    }
    _Str1 = _Str1 + 0x1d4;
    if (0x5f2eab < (int)_Str1) {
      thunk_FUN_0045d210(DAT_004da468);
      uStack_4 = 2;
      thunk_FUN_00473bd0();
      uStack_4 = 0xffffffff;
      if (iStack_420 != 0) {
        iVar3 = iStack_420 + -4;
        FUN_004b3526(iStack_420,0x10,*(undefined4 *)(iStack_420 + -4),thunk_FUN_0040e270);
        thunk_FUN_0049a740(iVar3,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
      }
      ExceptionList = pvStack_c;
      return;
    }
  } while( true );
}


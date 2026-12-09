/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045a660 FUN_0045a660
 * Signature and identifiers may be inferred. Body: 0045a660-0045a8be
 * Decompiler message: 
 */

void FUN_0045a660(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  uint local_62c;
  uint local_628;
  undefined1 local_624 [24];
  char local_60c;
  char local_60b [255];
  char local_50c [256];
  undefined1 local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c528b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  uVar2 = thunk_FUN_0049a270(param_3,0x39,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  *param_1 = uVar2;
  param_1[1] = param_2;
  uVar2 = thunk_FUN_0049a380(0,0x3b,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  param_1[4] = uVar2;
  param_1[2] = 0;
  param_1[3] = 0;
  thunk_FUN_004a4870(param_4,0,1);
  local_4 = 0;
  cVar1 = thunk_FUN_004a4b30(local_40c,0x400);
  do {
    if (cVar1 == '\0') {
      local_4 = 0xffffffff;
      thunk_FUN_004a4a00();
      ExceptionList = local_c;
      return;
    }
    iVar3 = FUN_004b361a(local_40c,s__s__u__u__s_004da430,&local_60c,&local_62c,&local_628,local_50c
                        );
    if ((iVar3 == 4) && (local_62c < local_628)) {
      uVar5 = 0xffffffff;
      pcVar6 = local_50c;
      do {
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
      } while (cVar1 != '\0');
      if (8 < ~uVar5 - 1) goto LAB_0045a85e;
      iVar3 = thunk_FUN_00413e50(param_2,&local_60c);
      if (iVar3 < 0) {
        if (local_60c == '#') {
          pcVar6 = local_60b;
          cVar1 = local_60b[0];
          while ((cVar1 != '\0' && (iVar4 = FUN_004b3340((int)*pcVar6), iVar4 != 0))) {
            cVar1 = pcVar6[1];
            pcVar6 = pcVar6 + 1;
          }
          if (*pcVar6 == '\0') {
            iVar3 = FUN_004b31fd(local_60b);
          }
        }
        if (-1 < iVar3) goto LAB_0045a81b;
        iVar4 = _strncmp(&local_60c,&DAT_004da428,4);
        if (iVar4 == 0) {
          pcVar6 = local_60b + 3;
          cVar1 = local_60b[3];
          while ((cVar1 != '\0' && (iVar4 = FUN_004b3340((int)*pcVar6), iVar4 != 0))) {
            cVar1 = pcVar6[1];
            pcVar6 = pcVar6 + 1;
          }
          if (*pcVar6 == '\0') {
            iVar3 = FUN_004b31fd(local_60b + 3);
          }
        }
        if (-1 < iVar3) goto LAB_0045a81b;
        pcVar6 = s_WARNING__anim___s__not_found__004da400;
        goto LAB_0045a86d;
      }
LAB_0045a81b:
      iVar4 = thunk_FUN_00413dd0(param_2,iVar3);
      thunk_FUN_0045a4b0(param_1,iVar3,(local_62c * iVar4) / local_628,local_50c);
    }
    else {
LAB_0045a85e:
      pcVar6 = s_WARNING__parse_error__004da3e4;
LAB_0045a86d:
      thunk_FUN_004a4ac0(local_624,pcVar6,&local_60c);
    }
    cVar1 = thunk_FUN_004a4b30(local_40c,0x400);
  } while( true );
}


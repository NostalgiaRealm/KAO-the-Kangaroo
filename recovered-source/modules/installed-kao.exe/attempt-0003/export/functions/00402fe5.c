/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402fe5 thunk_FUN_00441df0
 * Signature and identifiers may be inferred. Body: 00402fe5-00402fe9
 * Decompiler message: 
 */

undefined4
thunk_FUN_00441df0(undefined4 *param_1,int *param_2,int param_3,undefined4 param_4,
                  undefined4 param_5)

{
  char cVar1;
  int iVar2;
  uint *puVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  char *pcVar7;
  bool bVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int *piVar13;
  byte *pbVar14;
  undefined4 *puVar15;
  uint uStack_f54;
  undefined4 uStack_f50;
  int iStack_f4c;
  undefined4 *puStack_f48;
  char *pcStack_f44;
  int aiStack_f40 [3];
  undefined1 auStack_f34 [4];
  undefined4 uStack_f30;
  undefined1 auStack_f2c [4];
  uint uStack_f28;
  undefined1 auStack_f24 [24];
  char cStack_f0c;
  char acStack_f0b [2047];
  undefined1 uStack_70c;
  byte abStack_70b [1791];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c51bb;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  FUN_004b364e(&cStack_f0c,s_world__s__s_004d26d8,param_4,param_5);
  thunk_FUN_004a4870(&cStack_f0c,0,1);
  DAT_0054c07c = auStack_f24;
  iVar10 = 0;
  uStack_4 = 0;
  DAT_005495c0 = 0;
  uStack_f54 = 0xf;
  DAT_00546db4 = 0;
  iStack_f4c = 0;
  iVar2 = thunk_FUN_004400f0(&cStack_f0c,0x800);
  if (iVar2 != 0) {
    puStack_f48 = param_1;
    do {
      iVar11 = 0;
      iVar2 = thunk_FUN_00441960(&cStack_f0c,&uStack_f50);
      if (iVar2 == 0) {
        thunk_FUN_00441410(uStack_f50);
      }
      else if (iVar2 == 1) {
        uStack_f54 = thunk_FUN_00441a90(uStack_f50);
      }
      else if (iVar2 == 2) {
        if (DAT_00546db4 == 0) {
          thunk_FUN_0043ffd0(s__endif__without__if___004d25e8);
        }
        uStack_f54 = 0xffffffff;
        DAT_00546db4 = DAT_00546db4 - 1;
        if (DAT_00546db4 != 0) {
          puVar3 = &DAT_00549ee0;
          uVar12 = DAT_00546db4;
          do {
            uVar9 = *puVar3;
            if (puVar3[2] != 0) {
              uVar9 = ~uVar9;
            }
            uStack_f54 = uStack_f54 & uVar9;
            puVar3 = puVar3 + 3;
            uVar12 = uVar12 - 1;
          } while (uVar12 != 0);
        }
        uStack_f54 = uStack_f54 & 0xf;
        if (uStack_f54 == 0) {
          thunk_FUN_0043ffd0(s_this_should_never_happend_004d25c8);
        }
      }
      else if (iVar2 == 3) {
        if ((DAT_00546db4 == 0) || ((&DAT_00549edc)[DAT_00546db4 * 3] != 0)) {
          thunk_FUN_0043ffd0(s__else__without__if___004d2620);
        }
        uVar12 = DAT_00546db4;
        uStack_f54 = 0xffffffff;
        (&DAT_00549edc)[DAT_00546db4 * 3] = 1;
        if (uVar12 != 0) {
          puVar3 = &DAT_00549ee0;
          do {
            uVar9 = *puVar3;
            if (puVar3[2] != 0) {
              uVar9 = ~uVar9;
            }
            uStack_f54 = uStack_f54 & uVar9;
            puVar3 = puVar3 + 3;
            uVar12 = uVar12 - 1;
          } while (uVar12 != 0);
        }
        uStack_f54 = uStack_f54 & 0xf;
        if (uStack_f54 == 0) {
          thunk_FUN_0043ffd0(s_dead_code_after_ELSE_004d2604);
        }
      }
      else {
        if (iVar10 == param_3) {
          thunk_FUN_0043ffd0(s_More_than__i_lines__004d2690,param_3);
          break;
        }
        bVar8 = false;
        pcVar7 = &cStack_f0c;
        cVar1 = cStack_f0c;
        while (cVar1 != '\0') {
          if (cVar1 == '\"') {
            bVar8 = (bool)(bVar8 ^ 1);
          }
          pcVar4 = pcVar7 + 1;
          pcVar7 = pcVar7 + 1;
          cVar1 = *pcVar4;
        }
        if (bVar8) {
          thunk_FUN_0043ffd0(s_String___s__must_have_even_numbe_004d263c,&cStack_f0c);
          goto LAB_004421ea;
        }
        thunk_FUN_00441610(&cStack_f0c,0x800);
        pcStack_f44 = _strstr(&cStack_f0c,&DAT_004d26d4);
        piVar13 = aiStack_f40;
        for (iVar2 = 7; iVar2 != 0; iVar2 = iVar2 + -1) {
          *piVar13 = 0;
          piVar13 = piVar13 + 1;
        }
        uStack_f28 = uStack_f54;
        if (pcStack_f44 == (char *)0x0) {
          pcVar7 = &cStack_f0c;
LAB_00442191:
          aiStack_f40[2] = FUN_004423c0(auStack_f34,pcVar7);
        }
        else {
          pcStack_f44[1] = '\0';
          *pcStack_f44 = '\0';
          pcVar7 = (char *)thunk_FUN_0042ef00(&cStack_f0c);
          if (*pcVar7 != '\0') {
            pbVar14 = abStack_70b;
            while (iVar11 != 0x40) {
              pcVar4 = _strchr(pcVar7,0x26);
              if (pcVar4 != (char *)0x0) {
                *pcVar4 = '\0';
              }
              pcVar7 = (char *)thunk_FUN_0042ef00(pcVar7);
              if (*pcVar7 == '!') {
                *pbVar14 = *pbVar14 | 0x80;
                pcVar7 = (char *)thunk_FUN_0042ef00(pcVar7 + 1);
              }
              else {
                *pbVar14 = *pbVar14 & 0x7f;
              }
              iVar2 = thunk_FUN_00440950(pbVar14 + -1,pcVar7,&DAT_004d0d40,0x31);
              if (iVar2 == 2) goto LAB_004420e2;
              if (iVar2 == 3) {
                iVar11 = iVar11 + 1;
                pbVar14 = pbVar14 + 0x1c;
              }
              if ((pcVar4 == (char *)0x0) || (pcVar7 = pcVar4 + 1, pcVar4[1] == '\0'))
              goto LAB_004420e2;
            }
            thunk_FUN_0043ffd0(s_More_than__i_Lcommands_in_line__004d26ac,0x40);
          }
LAB_004420e2:
          aiStack_f40[1] =
               thunk_FUN_0049a450(&uStack_70c,iVar11 * 0x1c,2000,
                                  s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
          DAT_0054c078 = DAT_0054c078 + iVar11 * 0x1c;
          DAT_0054c074 = DAT_0054c074 + 1;
          aiStack_f40[0] = iVar11;
          pcVar7 = (char *)thunk_FUN_0042ef00(pcStack_f44 + 2);
          pcVar4 = _strstr(pcVar7,&DAT_004d26a8);
          if (pcVar4 == (char *)0x0) goto LAB_00442191;
          *pcVar4 = '\0';
          uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
          uVar6 = thunk_FUN_0042ef00(pcVar7);
          aiStack_f40[2] = FUN_004423c0(auStack_f34,uVar6);
          uStack_f30 = FUN_004423c0(auStack_f2c,uVar5);
        }
        DAT_0054c078 = DAT_0054c078 + 0x1c;
        DAT_0054c074 = DAT_0054c074 + 1;
        uVar5 = thunk_FUN_0049a450(aiStack_f40,0x1c,0x92d,
                                   s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
        iVar10 = iStack_f4c + 1;
        *puStack_f48 = uVar5;
        puStack_f48 = puStack_f48 + 1;
        iStack_f4c = iVar10;
      }
LAB_004421ea:
      iVar2 = thunk_FUN_004400f0(&cStack_f0c,0x800);
    } while (iVar2 != 0);
  }
  uVar12 = 0;
  if (DAT_00546db4 != 0) {
    puVar15 = &DAT_00549ee4;
    do {
      thunk_FUN_0043ffd0(s_Open_condition_in_line__i__004d2670,*puVar15);
      uVar12 = uVar12 + 1;
      puVar15 = puVar15 + 3;
    } while (uVar12 < DAT_00546db4);
  }
  DAT_0054c07c = (undefined1 *)0x0;
  uStack_4 = 0xffffffff;
  *param_2 = iVar10;
  uVar5 = DAT_005495c0;
  thunk_FUN_004a4a00();
  ExceptionList = pvStack_c;
  return uVar5;
}


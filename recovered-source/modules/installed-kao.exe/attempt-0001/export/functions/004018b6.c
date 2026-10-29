/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018b6 thunk_FUN_00453440
 * Signature and identifiers may be inferred. Body: 004018b6-004018ba
 * Decompiler message: 
 */

int thunk_FUN_00453440(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  undefined1 *puVar5;
  uint uVar6;
  byte *pbVar7;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  int iStack_41c;
  int iStack_418;
  int iStack_414;
  int iStack_410;
  int iStack_40c;
  int iStack_408;
  int iStack_404;
  undefined1 auStack_400 [1024];
  
  iStack_418 = 0;
  iStack_41c = 0;
  if ((param_4 == 0) || (param_4 == 1)) {
    pcVar10 = s__s_s_bmp_004d51d8;
  }
  else if ((param_4 == 2) || (param_4 == 3)) {
    pcVar10 = s__s_s_tga_004d51e4;
  }
  else {
    if (param_4 != 4) goto LAB_004534c3;
    pcVar10 = s__s_s_pcx_004d51f0;
  }
  FUN_004b364e(auStack_400,pcVar10,param_2,param_1);
LAB_004534c3:
  iVar4 = thunk_FUN_004a4770(auStack_400,param_3,param_5);
  if (iVar4 == 0) {
    switch(param_4) {
    case 0:
      thunk_FUN_004524a0(&iStack_41c,&iStack_418,&iStack_414,&iStack_410,auStack_400);
      break;
    case 1:
      thunk_FUN_00452710(&iStack_41c,&iStack_414,&iStack_410,auStack_400);
      break;
    case 2:
      thunk_FUN_00452cf0(&iStack_41c,&iStack_418,&iStack_414,&iStack_410,auStack_400);
      break;
    case 3:
      thunk_FUN_004528e0(&iStack_41c,&iStack_414,&iStack_410,auStack_400);
      break;
    case 4:
      thunk_FUN_00453150(&iStack_41c,&iStack_418,&iStack_414,&iStack_410,auStack_400);
    }
    iVar4 = iStack_418;
    iStack_404 = param_3;
    if (param_3 == 3) {
      uVar8 = iStack_414 * iStack_410;
      iStack_40c = iStack_41c;
      if (iStack_418 == 0) {
        if (uVar8 != 0) {
          pbVar7 = (byte *)(iStack_41c + 1);
          do {
            bVar1 = *pbVar7;
            *pbVar7 = 0xff;
            bVar2 = pbVar7[-1];
            pbVar7[-1] = 0xff;
            bVar3 = pbVar7[1];
            pbVar7[1] = 0xff;
            uVar8 = uVar8 - 1;
            pbVar7[2] = (byte)(((uint)bVar1 * 0x24b + (uint)bVar2 * 0x72 + (uint)bVar3 * 299) / 1000
                              );
            pbVar7 = pbVar7 + 4;
          } while (uVar8 != 0);
        }
      }
      else {
        iVar9 = 0;
        pbVar7 = (byte *)(iStack_418 + 2);
        do {
          *(char *)(iVar9 + iStack_418) =
               (char)(((uint)pbVar7[-1] * 0x24b + (uint)pbVar7[-2] * 0x72 + (uint)*pbVar7 * 299) /
                     1000);
          iVar9 = iVar9 + 1;
          pbVar7 = pbVar7 + 4;
        } while (iVar9 < 0x100);
        iVar9 = thunk_FUN_0049a380(uVar8 * 4,0x1e7,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
        uVar6 = 0;
        if (uVar8 != 0) {
          puVar5 = (undefined1 *)(iVar9 + 2);
          do {
            puVar5[-2] = 0xff;
            puVar5[-1] = 0xff;
            *puVar5 = 0xff;
            pbVar7 = (byte *)(uVar6 + iStack_40c);
            uVar6 = uVar6 + 1;
            puVar5[1] = *(undefined1 *)((uint)*pbVar7 + iVar4);
            puVar5 = puVar5 + 4;
          } while (uVar6 < uVar8);
        }
        iStack_408 = iVar9;
        thunk_FUN_0049a740(iStack_40c,0x1f2,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
        thunk_FUN_0049a740(iVar4,499,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
        iStack_41c = iVar9;
      }
      iStack_418 = 0;
      param_3 = 2;
    }
    if (param_5 != 0) {
      thunk_FUN_00499fd0(&iStack_41c,iStack_418,&iStack_414,&iStack_410,param_3);
    }
    iVar4 = (*DAT_005ccdb4)(iStack_414,iStack_410,iStack_41c,iStack_418,param_3,0);
    thunk_FUN_0049a740(iStack_41c,0x232,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
    if (iStack_418 != 0) {
      thunk_FUN_0049a740(iStack_418,0x232,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
    }
    thunk_FUN_004a47f0(auStack_400,iStack_404,param_5,iVar4);
  }
  return iVar4;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b5e thunk_FUN_0040cfb0
 * Signature and identifiers may be inferred. Body: 00401b5e-00401b62
 * Decompiler message: 
 */

void thunk_FUN_0040cfb0(int param_1,undefined4 param_2,int *param_3,undefined4 param_4,
                       undefined4 param_5,uint param_6)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  char acStack_400 [1024];
  
  *(uint *)(param_1 + 0x14) = ~param_6;
  iVar2 = thunk_FUN_00473140(param_2,acStack_400);
  if (iVar2 == 0) {
    uVar4 = 0xffffffff;
    pcVar7 = &DAT_004cd718;
    do {
      pcVar8 = pcVar7;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar8 = pcVar7 + 1;
      cVar1 = *pcVar7;
      pcVar7 = pcVar8;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar7 = pcVar8 + -uVar4;
    pcVar8 = acStack_400;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar8 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      pcVar8 = pcVar8 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar8 = *pcVar7;
      pcVar7 = pcVar7 + 1;
      pcVar8 = pcVar8 + 1;
    }
  }
  uVar4 = 0xffffffff;
  iVar2 = 0;
  pcVar7 = acStack_400;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    cVar1 = *pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (cVar1 != '\0');
  iVar6 = ~uVar4 - 1;
  if (0 < iVar6) {
    do {
      iVar3 = FUN_004b3340((int)acStack_400[iVar2]);
      if ((iVar3 == 0) && (acStack_400[iVar2] != '-')) break;
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar6);
  }
  if (iVar2 == iVar6) {
    iVar2 = FUN_004b31fd();
    iVar6 = thunk_FUN_0043c490(param_4);
    if ((iVar2 < -1) || (iVar6 <= iVar2)) {
      thunk_FUN_0042ec60(s__s__anim_number___i__out_of_rang_004cd6e4,param_5,iVar2,iVar6 + -1);
    }
  }
  else {
    iVar2 = thunk_FUN_0043c4c0(param_4,acStack_400);
    if (iVar2 < 0) {
      iVar6 = __strcmpi(acStack_400,(char *)&DAT_004cd6e0);
      if (iVar6 != 0) {
        iVar6 = __strcmpi(acStack_400,&DAT_004cd718);
        if (iVar6 != 0) {
          thunk_FUN_0042ec60(s__s__anim___s__not_found__004cd6c0,param_5,acStack_400);
          goto LAB_0040d0da;
        }
      }
      iVar2 = -1;
    }
  }
LAB_0040d0da:
  *param_3 = iVar2;
  *(undefined4 *)(param_1 + 0x14) = 1;
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016bd thunk_FUN_004a4870
 * Signature and identifiers may be inferred. Body: 004016bd-004016c1
 * Decompiler message: 
 */

undefined4 * __thiscall
thunk_FUN_004a4870(undefined4 *param_1,undefined4 param_2,undefined1 param_3,char param_4)

{
  char *pcVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  byte bVar8;
  undefined1 uStack00000009;
  undefined1 uStack0000000a;
  undefined1 uStack0000000b;
  
  uVar3 = thunk_FUN_0049a270(param_2,4,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
  *(undefined1 *)(param_1 + 5) = param_3;
  *param_1 = uVar3;
  param_1[1] = 0;
  param_1[4] = 0;
  if (param_4 == '\0') {
    iVar6 = FUN_004b4199(uVar3,&DAT_004d30f8);
    if (iVar6 != 0) {
      uVar3 = thunk_FUN_0042ee80(iVar6);
      param_1[3] = uVar3;
      uVar3 = thunk_FUN_0049a380(uVar3,0x20,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
      param_1[2] = uVar3;
      uVar3 = FUN_004b53bc(uVar3,1,param_1[3],iVar6);
      param_1[3] = uVar3;
      FUN_004b40cc(iVar6);
      return param_1;
    }
    param_1[2] = 0;
    param_1[3] = 0;
  }
  else {
    uVar3 = thunk_FUN_0049ac00(uVar3,1,10,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
    uVar4 = thunk_FUN_0049b0f0(uVar3,0xb,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
    param_1[3] = uVar4;
    uVar4 = thunk_FUN_0049a8d0(uVar4,uVar3,0xc,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
    param_1[2] = uVar4;
    thunk_FUN_0049aa80(uVar3,0xd,s_C__Tate_Tatuator_denis_asrc_Text_004df8ec);
    if (DAT_005cce4c != 0) {
      uVar7 = 0;
      param_3 = 0x74;
      uStack0000000a = 0x74;
      uStack00000009 = 0x61;
      uStack0000000b = 0x65;
      bVar8 = 0x12;
      if (param_1[3] != 0) {
        do {
          uVar5 = uVar7 & 0x80000003;
          pcVar1 = (char *)(uVar7 + param_1[2]);
          bVar2 = *(byte *)(uVar7 + param_1[2]);
          if ((int)uVar5 < 0) {
            uVar5 = (uVar5 - 1 | 0xfffffffc) + 1;
          }
          uVar7 = uVar7 + 1;
          *pcVar1 = ((&param_3)[uVar5] ^ bVar2) - bVar8;
          bVar8 = bVar2;
        } while (uVar7 < (uint)param_1[3]);
        return param_1;
      }
    }
  }
  return param_1;
}


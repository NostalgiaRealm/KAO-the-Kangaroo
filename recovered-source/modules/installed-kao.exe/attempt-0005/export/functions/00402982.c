/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402982 thunk_FUN_00452710
 * Signature and identifiers may be inferred. Body: 00402982-00402986
 * Decompiler message: 
 */

void thunk_FUN_00452710(undefined4 *param_1,uint *param_2,uint *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  short asStack_38 [5];
  int iStack_2e;
  int iStack_2a;
  uint uStack_26;
  uint uStack_22;
  short sStack_1c;
  int iStack_1a;
  
  uVar1 = thunk_FUN_0049ac00(param_4,1,0x60,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a830(asStack_38,0x36,uVar1,0x62,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if ((((asStack_38[0] != 0x4d42) || (iStack_2a != 0x28)) || (sStack_1c != 0x18)) ||
     ((iStack_1a != 0 || (iStack_2e != 0x36)))) {
    thunk_FUN_0042ec60(s_bmpTC_Load____s___not_supported_B_004d502c,param_4);
  }
  if (((uStack_26 & 3) != 0) || (uStack_26 == 0)) {
    thunk_FUN_0042ec60(s_bmpTC_Load____s___invlid_bitmap_w_004d4ffc,param_4);
  }
  if (uStack_22 == 0) {
    thunk_FUN_0042ec60(s_bmpTC_Load____s___invlid_bitmap_h_004d4fcc,param_4);
  }
  iVar2 = thunk_FUN_0049a8d0(uStack_22 * uStack_26 * 3,uVar1,0x8a,
                             s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_2 = uStack_26;
  *param_3 = uStack_22;
  puVar3 = (undefined1 *)
           thunk_FUN_0049a380(uStack_22 * uStack_26 * 4,0x8e,
                              s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uVar5 = 0;
  *param_1 = puVar3;
  if (uStack_22 != 0) {
    do {
      uVar6 = 0;
      puVar4 = (undefined1 *)(iVar2 + ((uStack_22 - uVar5) + -1) * uStack_26 * 3);
      if (uStack_26 != 0) {
        do {
          *puVar3 = *puVar4;
          puVar3[1] = puVar4[1];
          puVar3[2] = puVar4[2];
          puVar3[3] = 0xff;
          puVar3 = puVar3 + 4;
          uVar6 = uVar6 + 1;
          puVar4 = puVar4 + 3;
        } while (uVar6 < uStack_26);
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < uStack_22);
  }
  thunk_FUN_0049aa80(uVar1,0x9b,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a740(iVar2,0x9c,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}


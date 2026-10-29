/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040142e thunk_FUN_004524a0
 * Signature and identifiers may be inferred. Body: 0040142e-00401432
 * Decompiler message: 
 */

void thunk_FUN_004524a0(int *param_1,int *param_2,uint *param_3,uint *param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  short asStack_438 [5];
  int iStack_42e;
  int iStack_42a;
  uint uStack_426;
  uint uStack_422;
  short sStack_41c;
  int iStack_41a;
  undefined4 auStack_400 [256];
  
  uVar1 = thunk_FUN_0049ac00(param_5,1,0x18,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a830(asStack_438,0x36,uVar1,0x1a,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if ((((asStack_438[0] != 0x4d42) || (iStack_42a != 0x28)) || (sStack_41c != 8)) ||
     ((iStack_41a != 0 || (iStack_42e != 0x436)))) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___not_supported_B_004d4f6c,param_5);
  }
  if ((((uStack_426 & 3) != 0) || (uStack_426 == 0)) || (0x400 < uStack_426)) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___invlid_bitmap_w_004d4f3c,param_5);
  }
  if (uStack_422 == 0) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___invlid_bitmap_h_004d4f0c,param_5);
  }
  *param_3 = uStack_426;
  *param_4 = uStack_422;
  iVar2 = thunk_FUN_0049a380(0x400,0x42,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_2 = iVar2;
  iVar3 = thunk_FUN_0049a380(uStack_422 * uStack_426,0x43,
                             s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_1 = iVar3;
  thunk_FUN_0049a830(iVar2,0x400,uVar1,0x45,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  puVar4 = (undefined1 *)(iVar2 + 3);
  iVar2 = 0x100;
  do {
    *puVar4 = 0xff;
    puVar4 = puVar4 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_0049a830(iVar3,uStack_422 * uStack_426,uVar1,0x48,
                     s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uVar5 = 0;
  if ((uStack_422 & 0xfffffffe) != 0) {
    do {
      puVar8 = (undefined4 *)(uVar5 * uStack_426 + iVar3);
      puVar7 = puVar8;
      puVar9 = auStack_400;
      for (uVar6 = uStack_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar9 = *puVar7;
        puVar7 = puVar7 + 1;
        puVar9 = puVar9 + 1;
      }
      for (uVar6 = uStack_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar9 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        puVar9 = (undefined4 *)((int)puVar9 + 1);
      }
      puVar7 = (undefined4 *)(((uStack_422 - uVar5) + -1) * uStack_426 + iVar3);
      for (uVar6 = uStack_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar8 = *puVar7;
        puVar7 = puVar7 + 1;
        puVar8 = puVar8 + 1;
      }
      for (uVar6 = uStack_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar8 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        puVar8 = (undefined4 *)((int)puVar8 + 1);
      }
      puVar8 = auStack_400;
      puVar7 = (undefined4 *)(((uStack_422 - uVar5) + -1) * uStack_426 + iVar3);
      for (uVar6 = uStack_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar7 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
      }
      uVar5 = uVar5 + 1;
      for (uVar6 = uStack_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar7 = *(undefined1 *)puVar8;
        puVar8 = (undefined4 *)((int)puVar8 + 1);
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      }
    } while (uVar5 < uStack_422 >> 1);
  }
  thunk_FUN_0049aa80(uVar1,0x50,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004524a0 FUN_004524a0
 * Signature and identifiers may be inferred. Body: 004524a0-00452684
 * Decompiler message: 
 */

void FUN_004524a0(int *param_1,int *param_2,uint *param_3,uint *param_4,undefined4 param_5)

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
  short local_438 [5];
  int local_42e;
  int local_42a;
  uint local_426;
  uint uStack_422;
  short local_41c;
  int local_41a;
  undefined4 auStack_400 [256];
  
  uVar1 = thunk_FUN_0049ac00(param_5,1,0x18,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a830(local_438,0x36,uVar1,0x1a,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if ((((local_438[0] != 0x4d42) || (local_42a != 0x28)) || (local_41c != 8)) ||
     ((local_41a != 0 || (local_42e != 0x436)))) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___not_supported_B_004d4f6c,param_5);
  }
  if ((((local_426 & 3) != 0) || (local_426 == 0)) || (0x400 < local_426)) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___invlid_bitmap_w_004d4f3c,param_5);
  }
  if (uStack_422 == 0) {
    thunk_FUN_0042ec60(s_bmp8B_Load____s___invlid_bitmap_h_004d4f0c,param_5);
  }
  *param_3 = local_426;
  *param_4 = uStack_422;
  iVar2 = thunk_FUN_0049a380(0x400,0x42,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_2 = iVar2;
  iVar3 = thunk_FUN_0049a380(uStack_422 * local_426,0x43,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0
                            );
  *param_1 = iVar3;
  thunk_FUN_0049a830(iVar2,0x400,uVar1,0x45,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  puVar4 = (undefined1 *)(iVar2 + 3);
  iVar2 = 0x100;
  do {
    *puVar4 = 0xff;
    puVar4 = puVar4 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_0049a830(iVar3,uStack_422 * local_426,uVar1,0x48,
                     s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uVar5 = 0;
  if ((uStack_422 & 0xfffffffe) != 0) {
    do {
      puVar8 = (undefined4 *)(uVar5 * local_426 + iVar3);
      puVar7 = puVar8;
      puVar9 = auStack_400;
      for (uVar6 = local_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar9 = *puVar7;
        puVar7 = puVar7 + 1;
        puVar9 = puVar9 + 1;
      }
      for (uVar6 = local_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar9 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        puVar9 = (undefined4 *)((int)puVar9 + 1);
      }
      puVar7 = (undefined4 *)(((uStack_422 - uVar5) + -1) * local_426 + iVar3);
      for (uVar6 = local_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar8 = *puVar7;
        puVar7 = puVar7 + 1;
        puVar8 = puVar8 + 1;
      }
      for (uVar6 = local_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar8 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        puVar8 = (undefined4 *)((int)puVar8 + 1);
      }
      puVar8 = auStack_400;
      puVar7 = (undefined4 *)(((uStack_422 - uVar5) + -1) * local_426 + iVar3);
      for (uVar6 = local_426 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *puVar7 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar7 = puVar7 + 1;
      }
      uVar5 = uVar5 + 1;
      for (uVar6 = local_426 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined1 *)puVar7 = *(undefined1 *)puVar8;
        puVar8 = (undefined4 *)((int)puVar8 + 1);
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      }
    } while (uVar5 < uStack_422 >> 1);
  }
  thunk_FUN_0049aa80(uVar1,0x50,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}


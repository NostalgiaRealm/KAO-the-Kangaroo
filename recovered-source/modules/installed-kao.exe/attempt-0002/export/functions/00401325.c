/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401325 thunk_FUN_00431d90
 * Signature and identifiers may be inferred. Body: 00401325-00401329
 * Decompiler message: 
 */

void thunk_FUN_00431d90(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  DAT_0052620c = thunk_FUN_0049a540(DAT_0053eb78 * 0x7c,0x342,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar2 = 0;
  if (DAT_0053eb78 != 0) {
    puVar1 = (undefined4 *)(DAT_0052620c + 100);
    do {
      puVar1[1] = 0xffffffff;
      *puVar1 = 0xffffffff;
      *(undefined1 *)(puVar1 + -0x19) = 1;
      *(undefined1 *)((int)puVar1 + -99) = 0;
      puVar1[-2] = 0;
      puVar1[-1] = 4;
      puVar1[-6] = 0;
      puVar1[-4] = 0;
      puVar1[-5] = 0;
      puVar1[-3] = 0;
      puVar1[-0x18] = 0x24;
      *(undefined2 *)(puVar1 + -0x17) = 0;
      *(undefined2 *)((int)puVar1 + -0x5a) = 0;
      *(undefined2 *)(puVar1 + -0x16) = 0;
      puVar1[-7] = 0x3f800000;
      puVar1[2] = 0;
      puVar1[3] = 0xffffff;
      puVar1[4] = 0;
      *(undefined1 *)(puVar1 + 5) = 1;
      puVar1[-0xb] = 0;
      uVar2 = uVar2 + 1;
      puVar1[-10] = 0;
      puVar1[-9] = 0;
      puVar1 = puVar1 + 0x1f;
    } while (uVar2 < DAT_0053eb78);
  }
  return;
}


/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441be0 FUN_00441be0
 * Signature and identifiers may be inferred. Body: 00441be0-00441c77
 * Decompiler message: 
 */

undefined1 * FUN_00441be0(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  
  puVar1 = DAT_0047d7dc;
  if (DAT_0047d7e0 == (undefined1 *)0x0) {
    puVar1 = VirtualAlloc((LPVOID)0x0,0x1000,0x1000,0x40);
    *puVar1 = DAT_0047d7dc;
    FUN_00402844((undefined4 *)&DAT_0047b938,puVar1 + 1,2);
    iVar2 = FUN_00441bd8((int)puVar1 + 5,0x441bb8);
    *(int *)((int)puVar1 + 6) = iVar2;
    puVar3 = (undefined1 *)((int)puVar1 + 10);
    do {
      puVar4 = puVar3;
      *puVar4 = 0xe8;
      iVar2 = FUN_00441bd8((int)puVar4,(int)(puVar1 + 1));
      *(int *)(puVar4 + 1) = iVar2;
      *(undefined1 **)(puVar4 + 5) = DAT_0047d7e0;
      puVar3 = puVar4 + 0xd;
      DAT_0047d7e0 = puVar4;
    } while ((int)(puVar4 + 0xd) - (int)puVar1 < 0xffc);
  }
  DAT_0047d7dc = puVar1;
  puVar3 = DAT_0047d7e0;
  puVar1 = (undefined4 *)(DAT_0047d7e0 + 5);
  DAT_0047d7e0 = (undefined1 *)*(undefined4 *)(DAT_0047d7e0 + 5);
  *puVar1 = in_stack_00000004;
  *(undefined4 *)(puVar3 + 9) = in_stack_00000008;
  return puVar3;
}


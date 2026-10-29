/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042aa04 FUN_0042aa04
 * Signature and identifiers may be inferred. Body: 0042aa04-0042aa73
 * Decompiler message: 
 */

undefined1 FUN_0042aa04(void)

{
  char cVar1;
  undefined1 uVar2;
  int in_stack_00000004;
  
  uVar2 = *(int *)(DAT_0047d75c + 4) != 0;
  if ((*(char *)(in_stack_00000004 + -1) != '\0') && (DAT_0047d778 == '\x02')) {
    cVar1 = (**(code **)(*DAT_0047d758 + 0x50))();
    if ((cVar1 == '\0') && (DAT_0047d758[0x24] != 0)) {
      if ((int *)DAT_0047d758[0x24] != (int *)0x0) {
        uVar2 = FUN_00403020((int *)DAT_0047d758[0x24],*(undefined4 *)(DAT_0047d75c + 4),
                             DAT_0047d758);
      }
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012e4 reviewed_ilt_target_004b19c0
 * Signature and identifiers may be inferred. Body: 004012e4-004012e8
 * Decompiler message: 
 */

uint reviewed_ilt_target_004b19c0(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)0x0;
  if (DAT_004d2d48 != 1) {
    piVar1 = DAT_00647340;
    if (DAT_00647340 == (int *)0x0) {
      iVar2 = 0;
      piVar1 = (int *)0x0;
      if (0 < DAT_006473c0 + -1) {
        piVar1 = &DAT_00645300;
        do {
          if ((piVar1[-0x27] == 0) ||
             ((uint)(piVar1[-3] + *piVar1) < (uint)piVar1[(DAT_004d2d48 != 2) - 0x19]))
          goto LAB_004b1a1c;
          iVar2 = iVar2 + 1;
          piVar1 = piVar1 + 0x44;
        } while (iVar2 < DAT_006473c0 + -1);
      }
      return CONCAT31((int3)((uint)piVar1 >> 8),1);
    }
  }
LAB_004b1a1c:
  return (uint)piVar1 & 0xffffff00;
}


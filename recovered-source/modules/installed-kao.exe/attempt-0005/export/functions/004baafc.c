/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004baafc FUN_004baafc
 * Signature and identifiers may be inferred. Body: 004baafc-004babac
 * Decompiler message: 
 */

undefined4 * FUN_004baafc(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  if (DAT_0064810c == DAT_006480e8) {
    iVar2 = CallDLL(DAT_00648118,0,DAT_00648110,(DAT_006480e8 * 5 + 0x50) * 4);
    if (iVar2 == 0) {
      return (undefined4 *)0x0;
    }
    DAT_006480e8 = DAT_006480e8 + 0x10;
    DAT_00648110 = iVar2;
  }
  puVar1 = (undefined4 *)(DAT_00648110 + DAT_0064810c * 0x14);
  iVar2 = CallDLL(DAT_00648118,8,0x41c4);
  puVar1[4] = iVar2;
  if (iVar2 != 0) {
    iVar2 = CallDLL(0,0x100000,0x2000,4);
    puVar1[3] = iVar2;
    if (iVar2 != 0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_0064810c = DAT_0064810c + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    CallDLL(DAT_00648118,0,puVar1[4]);
  }
  return (undefined4 *)0x0;
}


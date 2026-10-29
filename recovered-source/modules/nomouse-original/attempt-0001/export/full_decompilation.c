/* Ghidra-generated inspection pseudocode, not original source or a buildable reconstruction. module=nomouse-original sha256=ee3783fa06b70c97b5706f1b7d90216eb0d4c48f5a92a6ebff325d43aa0b233d */
/* Module: nomouse-original; SHA256: ee3783fa06b70c97b5706f1b7d90216eb0d4c48f5a92a6ebff325d43aa0b233d
 * Function: 0000:0100 nomouse_original_entry
 * Signature and identifiers may be inferred. Body: 0000:0100-0000:010f
 * Decompiler message: 
 */

void nomouse_original_entry(void)

{
  undefined2 unaff_DS;
  
  *(undefined2 *)0x11e = 0x12;
                    /* WARNING: Could not recover jumptable at 0x0000010c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(ulong)*(uint *)0x11c)();
  return;
}



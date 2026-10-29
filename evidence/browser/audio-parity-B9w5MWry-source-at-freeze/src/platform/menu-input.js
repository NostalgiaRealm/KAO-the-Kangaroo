/** Browser menu adaptation. Gameplay still receives the original digital actions. */
export function menuControls(container) {
  return [...container.querySelectorAll('button,select,input[type="range"],summary')]
    .filter(control => !control.disabled && !control.matches?.(':disabled') && control.getClientRects().length && outsideCollapsedDetails(control));
}

function outsideCollapsedDetails(control) {
  // Chromium retains layout boxes for descendants after a details section is
  // closed. Only its first summary remains focusable, even with nonempty rects.
  for (let parent = control.parentElement; parent; parent = parent.parentElement) {
    if (parent.tagName !== 'DETAILS' || parent.open) continue;
    const summary = [...parent.children].find(child => child.tagName === 'SUMMARY');
    if (!summary?.contains(control)) return false;
  }
  return true;
}

function adjustControl(control, direction) {
  if (!control) return false;
  const previous = control.value;
  if (control.tagName === 'SELECT') {
    for (let index = control.selectedIndex + direction; index >= 0 && index < control.options.length; index += direction) {
      const option = control.options[index];
      if (!option.disabled && !option.parentElement?.disabled) { control.selectedIndex = index; break; }
    }
  } else if (control.tagName === 'INPUT' && control.type === 'range') control.stepUp(direction);
  else return false;
  if (control.value === previous) return false;
  const EventType = control.ownerDocument?.defaultView?.Event || Event;
  control.dispatchEvent(new EventType('input', { bubbles: true }));
  control.dispatchEvent(new EventType('change', { bubbles: true }));
  return true;
}

export function navigateMenuControls(container, actions, { activeElement = container.ownerDocument?.activeElement, confirm = false, wrap = true } = {}) {
  const controls = menuControls(container), pressed = actions.pressed;
  if (!controls.length) return { activated: false, changed: false };
  let index = controls.indexOf(activeElement);
  if (pressed.has('forward') || pressed.has('backward')) {
    const direction = pressed.has('forward') ? -1 : 1;
    index = index < 0 ? (direction < 0 ? controls.length - 1 : 0) : (wrap ? (index + direction + controls.length) % controls.length : Math.min(controls.length-1,Math.max(0,index+direction)));
    controls[index].focus();
  }
  const control = controls[index];
  const direction = Number(pressed.has('turnRight')) - Number(pressed.has('turnLeft'));
  const changed = direction ? adjustControl(control, direction) : false;
  const activated = confirm && ['BUTTON','SUMMARY'].includes(control?.tagName);
  if (activated) control.click();
  return { activated, changed };
}

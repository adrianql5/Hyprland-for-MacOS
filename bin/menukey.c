// menukey: pulsa en una app la opcion de menu que tiene asignado Cmd+<letra>,
// como si se hubiera pulsado ese atajo.
//
//   menukey W <pid>      -> "Cerrar pestana" / "Cerrar ventana" (lo que tenga en Cmd+W)
//   menukey Q <pid>      -> "Salir de <app>"
//   menukey -n W <pid>   -> solo dice que opcion pulsaria, sin pulsarla
//
// El pid se pasa a mano porque kAXFocusedApplicationAttribute no responde en
// macOS 26; el pid de primer plano lo da `lsappinfo front`.
//
// Por que no simular la pulsacion: el atajo que lo lanza (SUPER = ctrl+alt+cmd via
// Karabiner) aun esta pulsado, y macOS mezcla esos modificadores con el evento
// sintetico, asi que la app recibia ctrl+alt+cmd+W y no hacia nada. Pulsar la
// opcion de menu por Accesibilidad no depende del teclado y respeta lo que cada
// app entiende por Cmd+W, avisos de guardado incluidos.
//
// Sale con 0 si encontro y pulso la opcion, 1 si la app no tiene ninguna activa.
// Necesita Accesibilidad; lanzado por XaneWM, macOS se lo atribuye a XaneWM.
//
// Compilar: cc -O2 -framework ApplicationServices -o menukey menukey.c

#include <ApplicationServices/ApplicationServices.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool dry_run = false;

static CFTypeRef copy_attr(AXUIElementRef el, CFStringRef attr)
{
    CFTypeRef v = NULL;
    if (AXUIElementCopyAttributeValue(el, attr, &v) != kAXErrorSuccess) return NULL;
    return v;
}

// Opcion habilitada con el atajo Cmd+<key> exacto (modificadores 0 = solo Cmd).
static bool matches(AXUIElementRef item, char key)
{
    bool ok = false;
    CFTypeRef ch = copy_attr(item, kAXMenuItemCmdCharAttribute);
    CFTypeRef mods = copy_attr(item, kAXMenuItemCmdModifiersAttribute);
    CFTypeRef enabled = copy_attr(item, kAXEnabledAttribute);
    if (ch && CFGetTypeID(ch) == CFStringGetTypeID() && CFStringGetLength(ch) == 1 &&
        mods && CFGetTypeID(mods) == CFNumberGetTypeID() &&
        enabled && CFGetTypeID(enabled) == CFBooleanGetTypeID() && CFBooleanGetValue(enabled)) {
        int m = -1;
        CFNumberGetValue(mods, kCFNumberIntType, &m);
        UniChar c = CFStringGetCharacterAtIndex(ch, 0);
        ok = m == 0 && c < 128 && toupper((int)c) == key;
    }
    if (ch) CFRelease(ch);
    if (mods) CFRelease(mods);
    if (enabled) CFRelease(enabled);
    return ok;
}

// Recorre barra -> menus -> opciones -> submenus, y pulsa la primera que encaje.
static bool press(AXUIElementRef el, char key, int depth)
{
    if (depth > 5) return false;
    CFTypeRef role = copy_attr(el, kAXRoleAttribute);
    bool is_item = role && CFEqual(role, kAXMenuItemRole);
    if (role) CFRelease(role);
    if (is_item && matches(el, key)) {
        if (dry_run) {
            CFTypeRef title = copy_attr(el, kAXTitleAttribute);
            char buf[256] = "?";
            if (title && CFGetTypeID(title) == CFStringGetTypeID())
                CFStringGetCString(title, buf, sizeof buf, kCFStringEncodingUTF8);
            if (title) CFRelease(title);
            printf("%s\n", buf);
            return true;
        }
        return AXUIElementPerformAction(el, kAXPressAction) == kAXErrorSuccess;
    }

    CFTypeRef children = copy_attr(el, kAXChildrenAttribute);
    if (!children) return false;
    bool done = false;
    if (CFGetTypeID(children) == CFArrayGetTypeID()) {
        CFIndex n = CFArrayGetCount(children);
        for (CFIndex i = 0; i < n && !done; i++)
            done = press((AXUIElementRef)CFArrayGetValueAtIndex(children, i), key, depth + 1);
    }
    CFRelease(children);
    return done;
}

int main(int argc, char **argv)
{
    if (argc == 4 && !strcmp(argv[1], "-n")) { dry_run = true; argv++; argc--; }
    char *end = NULL;
    long pid = argc == 3 ? strtol(argv[2], &end, 10) : 0;
    if (argc != 3 || strlen(argv[1]) != 1 || !isalpha((unsigned char)argv[1][0]) ||
        !end || *end != '\0' || pid <= 0) {
        fprintf(stderr, "Usage: %s [-n] <letter> <pid>\n", argv[0]);
        return 2;
    }
    if (!AXIsProcessTrusted()) {
        fprintf(stderr, "menukey: sin permiso de Accesibilidad\n");
        return 2;
    }
    char key = (char)toupper((unsigned char)argv[1][0]);

    AXUIElementRef app = AXUIElementCreateApplication((pid_t)pid);
    if (!app) return 1;
    AXUIElementSetMessagingTimeout(app, 1.0);

    AXUIElementRef bar = (AXUIElementRef)copy_attr(app, kAXMenuBarAttribute);
    CFRelease(app);
    if (!bar) return 1;
    bool ok = press(bar, key, 0);
    CFRelease(bar);
    return ok ? 0 : 1;
}

<!--command_reference.md-->

### Starting TermiFlow
Once launched, TermiFlow operates in a command-driven terminal mode where you can:

### Available Commands (for command - handler mode)

#### 1. Application Launcher
Launch system applications directly from the terminal:
```bash
launch chrome          # Opens Chrome browser
launch code            # Opens VS Code editor
launch [application]   # Launch any registered application
```

#### 2. Custom Shortcuts
Define and use custom shortcuts for frequently used commands:
```bash
shortcut add chrome c          # Add shortcut 'c' for chrome
shortcut list                  # View all shortcuts
shortcut remove c                            # Remove the shortcut 'c' for chrome.
```

#### 3. Command History
View previously executed commands:
```bash
history list                        # Display command history
history clear                       # Clear command history
history goto [index]                # Display the command at the given history index.
```

#### 4. Theme Management
Theme names are case-insensitive. Dark and Light are enabled by default; optional
presets are disabled until activated for the current session.
```bash
theme dark                         # Apply and save the dark theme
theme list                         # List themes and active status
theme activate nord                # Enable Nord for this session
theme deactivate nord              # Disable Nord for this session
```

Applying an active theme saves it as the startup preference. Activation changes
are session-only. Built-in presets include Monochrome, Nord, Gruvbox, Dracula,
Teal, and Crimson. The application menu also offers `list`, `activate`,
`deactivate`, and `change` actions.

#### 5. System Stats
View system information:
```bash
stats                          # Display CPU (N/A), Memory, Uptime (Windows-focused)
``` 
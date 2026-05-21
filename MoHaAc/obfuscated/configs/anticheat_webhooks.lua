-- [[ Webhooks Configuration ]]
-- IMPORTANT: Replace the URLs below with your own Discord webhooks.
-- Get webhooks from: Discord Server Settings > Integrations > Webhooks
-- NEVER share or commit your webhook URLs publicly.

Webhooks = {}

-- Main Webhook for all detections (REQUIRED)
Webhooks.WebHook = ''

-- Webhook for logging connecting players (OPTIONAL)
Webhooks.WebHookConnect = ''

-- Webhook for saving player's screenshots, used for checking afterwards via OCR (OPTIONAL)
Webhooks.OCR = ''

-- Set different webhooks for different logs (OPTIONAL)
Webhooks.ExplosionWebhook = ''
Webhooks.AdminMenuLogs = ''
Webhooks.UnbanWebhook = ''

-- Username for all webhooks (OPTIONAL)
Webhooks.WebhookUsername = 'MoHa'

-- Decimal color for all webhooks (use https://spycolor.com) (OPTIONAL)
Webhooks.WebhookColor = 3669760

-- Profile picture (image) link for all webhooks (OPTIONAL)
Webhooks.WebhookAvatar = 'https://anticheat.moha.space/logo.gif'

-- Webhook fields will be mostly in one line (true) or every field on a new line (false) (REQUIRED)
Webhooks.WebhookInlines = true

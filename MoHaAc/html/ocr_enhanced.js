// MoHa Enhanced OCR Module
// Uses Tesseract.js for screenshot analysis to detect cheat overlays

class OCREngine {
    constructor() {
        this.worker = null;
        this.ready = false;
        this.cheatKeywords = [
            'ESP', 'WALLHACK', 'AIMBOT', 'TRIGGERBOT', 'NOCLIP',
            'GODMODE', 'SPEEDHACK', 'TELEPORT', 'RAPID FIRE',
            'PLAYER', 'DISTANCE', 'HEALTH', 'ARMOR', 'BOX',
            'SNIPER', 'SCAN', 'VISIBLE', 'ENEMY', 'FOV',
            'HEAD', 'BONE', 'SNAP', 'SMOOTH', 'LOCK',
            'RECOIL', 'SPREAD', 'NO SPREAD', 'CROSSHAIR',
            'CHAMS', 'GLOW', 'RADAR', 'MINIMAP'
        ];
        this.sensitivity = 0.5;
    }

    async init() {
        try {
            if (typeof Tesseract === 'undefined') {
                console.log('[OCR] Tesseract not available');
                return false;
            }
            this.worker = await Tesseract.createWorker('eng');
            this.ready = true;
            console.log('[MoHa] OCR Engine initialized');
            return true;
        } catch (e) {
            console.log(`[OCR] Init failed: ${e.message}`);
            return false;
        }
    }

    async analyzeScreenshot(imageData) {
        if (!this.ready || !imageData) return null;
        try {
            const { data: { text, words } } = await this.worker.recognize(imageData);
            if (!text || text.length === 0) return null;
            const lowerText = text.toLowerCase();
            let detections = [];
            for (const keyword of this.cheatKeywords) {
                const lowerKw = keyword.toLowerCase();
                let idx = lowerText.indexOf(lowerKw);
                while (idx !== -1) {
                    detections.push({
                        keyword: keyword,
                        position: idx,
                        confidence: 0
                    });
                    idx = lowerText.indexOf(lowerKw, idx + 1);
                }
            }
            if (words && words.length > 0) {
                for (const detection of detections) {
                    for (const word of words) {
                        if (word.text && word.text.toLowerCase() === detection.keyword.toLowerCase()) {
                            detection.confidence = word.confidence || 0;
                            break;
                        }
                    }
                }
            }
            return {
                detected: detections.length > 0,
                text: text.substring(0, 500),
                detections: detections,
                timestamp: Date.now()
            };
        } catch (e) {
            console.log(`[OCR] Analysis error: ${e.message}`);
            return null;
        }
    }

    async analyzeCanvas(canvas) {
        if (!this.ready || !canvas) return null;
        return await this.analyzeScreenshot(canvas.toDataURL('image/png'));
    }

    setSensitivity(val) {
        this.sensitivity = Math.max(0, Math.min(1, val));
    }

    async destroy() {
        if (this.worker) {
            await this.worker.terminate();
            this.worker = null;
            this.ready = false;
        }
    }
}

const OCR = new OCREngine();

window.OCREngine = OCR;
console.log('[MoHa] Enhanced OCR Module Loaded');

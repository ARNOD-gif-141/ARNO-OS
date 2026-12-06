package com.arnod.arno_link

import android.app.Notification
import android.content.ComponentName
import android.media.MediaMetadata
import android.media.session.MediaController
import android.media.session.MediaSessionManager
import android.media.session.PlaybackState
import android.os.Handler
import android.os.Looper
import android.service.notification.NotificationListenerService
import android.service.notification.StatusBarNotification
import io.flutter.plugin.common.EventChannel

// Listens to the phone's notifications (this is what makes "Arno Link" appear in Notification access).
class NotifService : NotificationListenerService() {
    companion object {
        @Volatile var sink: EventChannel.EventSink? = null
        val handler = Handler(Looper.getMainLooper())
    }

    private var msm: MediaSessionManager? = null
    private var cn: ComponentName? = null
    private var ctrls: List<MediaController> = emptyList()
    private var lastKey = ""
    private val cb = object : MediaController.Callback() {
        override fun onMetadataChanged(metadata: MediaMetadata?) { report() }
        override fun onPlaybackStateChanged(state: PlaybackState?) { report() }
        override fun onSessionDestroyed() { report() }
    }
    private val sessL = MediaSessionManager.OnActiveSessionsChangedListener { list -> bind(list ?: emptyList()) }

    // Any app that has a media session (YouTube Music, Google Files, Spotify, VLC...) is read directly, not by a fixed package list.
    override fun onListenerConnected() {
        try {
            val m = getSystemService(MEDIA_SESSION_SERVICE) as MediaSessionManager; msm = m
            val c = ComponentName(this, NotifService::class.java); cn = c
            m.addOnActiveSessionsChangedListener(sessL, c, handler)
            bind(m.getActiveSessions(c))
        } catch (_: Exception) {}
    }
    override fun onListenerDisconnected() { try { msm?.removeOnActiveSessionsChangedListener(sessL) } catch (_: Exception) {}; unbind() }
    private fun unbind() { for (c in ctrls) try { c.unregisterCallback(cb) } catch (_: Exception) {}; ctrls = emptyList() }
    private fun bind(list: List<MediaController>) {
        unbind(); ctrls = list
        for (c in list) try { c.registerCallback(cb, handler) } catch (_: Exception) {}
        report()
    }
    private fun report() {
        var pick: MediaController? = null
        for (c in ctrls) { val st = c.playbackState?.state; if (st == PlaybackState.STATE_PLAYING || st == PlaybackState.STATE_BUFFERING) { pick = c; break } }
        if (pick == null) for (c in ctrls) { if (c.metadata != null) { pick = c; break } }
        val md = pick?.metadata
        var title = md?.getString(MediaMetadata.METADATA_KEY_TITLE) ?: md?.getString(MediaMetadata.METADATA_KEY_DISPLAY_TITLE) ?: ""
        val artist = md?.getString(MediaMetadata.METADATA_KEY_ARTIST) ?: md?.getString(MediaMetadata.METADATA_KEY_ALBUM_ARTIST) ?: md?.getString(MediaMetadata.METADATA_KEY_DISPLAY_SUBTITLE) ?: ""
        val st = pick?.playbackState?.state
        val playing = st == PlaybackState.STATE_PLAYING || st == PlaybackState.STATE_BUFFERING
        if (title.isEmpty() && pick != null) title = pick.packageName   // a file with no tags still shows something
        val key = "$title|$artist|$playing|${pick?.packageName}"
        if (key == lastKey) return
        lastKey = key
        val m = hashMapOf<String, Any>("media" to true, "pkg" to (pick?.packageName ?: ""), "title" to title, "artist" to artist, "playing" to playing)
        handler.post { sink?.success(m) }
    }

    override fun onNotificationPosted(sbn: StatusBarNotification) { push(sbn, false) }
    override fun onNotificationRemoved(sbn: StatusBarNotification) { push(sbn, true) }

    private fun push(sbn: StatusBarNotification, removed: Boolean) {
        val n = sbn.notification ?: return
        if ((n.flags and Notification.FLAG_GROUP_SUMMARY) != 0) return
        val ex = n.extras
        val title = ex.getCharSequence(Notification.EXTRA_TITLE)?.toString() ?: ""
        val text = (ex.getCharSequence(Notification.EXTRA_BIG_TEXT) ?: ex.getCharSequence(Notification.EXTRA_TEXT))?.toString() ?: ""
        val m = hashMapOf<String, Any>("pkg" to sbn.packageName, "title" to title, "text" to text, "removed" to removed, "cat" to (n.category ?: ""))
        handler.post { sink?.success(m) }
    }
}

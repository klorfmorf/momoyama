"""The font characters of each version. A character's index is its character code."""

from tools.versions import current

WESTERN = "".join(map(chr, range(ord(" "), ord("~") + 1)))
JAPANESE = (
    "０１２３４５６７８９-!?　あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほ"
    "まみむめもやゆよらりるれろわをんっゃゅょがぎぐげござじずぜぞだぢづでどばびぶべぼぱぴぷぺ"
    "ぽぁぃぅぇぉアイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨ"
    "ラリルレロワヲンッャュョガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペポァィゥェォヴー"
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ！\"#'*+,—"
    "./:=？@。゛゜旅日記・決定×両必要数作成中削除見異常直一度最初始保存本体（）込接続修"
    "復場合内消全電源術江戸城町村山階視点切替北西東寺連戦巨大【】前「、」下止［］行〜入口水海"
    "人銀力金手花星火丸目時間茶店方思来外子男♪国地九州女出社員聞語卍長屋話家四文字川小池ヶ上"
    "流回落石◯氷犬神名警告発生島木客桜先向調艦愛夢仁王良早oingwakehc野表示破損現犯"
)

CHARACTERS = {"western": WESTERN, "japanese": JAPANESE}[current().characters]
